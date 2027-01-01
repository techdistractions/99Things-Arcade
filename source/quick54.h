/* Neon input guide, drawn with the same logical coordinates as the menu. */
static void qguide68(int x,int y,int kind,const char *name,const char *hint,int col){
 rect(x,y,44,38,0x293e50);rect(x,y,2,38,col);
 if(kind==0){rect(x+7,y+8,30,20,col);rect(x+9,y+10,26,16,0x293e50);for(int j=0;j<3;j++)for(int k=0;k<5;k++)rect(x+11+k*5,y+12+j*4,3,2,col);}
 else if(kind==1){rect(x+13,y+5,18,28,col);rect(x+15,y+7,14,24,0x293e50);rect(x+21,y+7,2,10,col);rect(x+15,y+17,14,2,col);}
 else if(kind==2){rect(x+19,y+5,6,20,col);rect(x+13,y+17,6,13,col);rect(x+19,y+25,15,7,col);rect(x+28,y+16,6,13,col);}
 else{rect(x+6,y+10,32,20,col);rect(x+8,y+12,28,16,0x293e50);rect(x+11,y+18,10,3,col);rect(x+14,y+15,3,9,col);rect(x+27,y+15,3,3,col);rect(x+31,y+21,3,3,col);}
 text(x+54,y+1,2,name,col);text(x+54,y+22,1,hint,0xffffff);
}
/* Both actions share one focus-only outline and a centred icon/text group. */
static void qaction69(int y,int active,int replay,const int *p){
 const char *label=replay?"REPLAY A GAME":"PLAY NEW GAME";
 int x=42+(508-(28+12+(int)strlen(label)*18-3))/2, cy=y+29, c=p[4];
 rect(42,y,508,58,p[1]);
 if(active){rect(42,y,508,2,c);rect(42,y+56,508,2,c);rect(42,y,2,58,c);rect(548,y,2,58,c);}
 if(!replay){for(int j=0;j<24;j++){int half=(j<12?j:23-j);rect(x,cy-12+j,2+half*2,1,c);}}
 else{/* Supersampled circular arrow, blended into the button background. */
 for(int yy=0;yy<28;yy++)for(int xx=0;xx<28;xx++){int hits=0;for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){float u=xx+(sx+.5f)/4,v=yy+(sy+.5f)/4,dx=u-13.5f,dy=v-14.5f,rr=sqrtf(dx*dx+dy*dy),ang=atan2f(dy,dx);int arc=rr>=8.5f&&rr<=11.5f&&(ang>=.35f||ang<=-0.65f);int head=u>=17&&u<=26&&v>=3&&v<=13&&v>=u-23&&v<=u-13;hits+=arc||head;}if(hits)rect(x+xx,cy-14+yy,1,1,hblend49(p[1],c,hits/16.f));}}

 text(x+40,y+18,3,label,c);
}
/* Independent, silent demonstration using the real classic engine. */
static void quick54(void){
 if(diff>3)diff=3;
 const int *p=hpal[hp49];static QDemo64 demo;char q[80];
 for(int y=0;y<720;y++)rect(0,y,1280,1,hblend49(p[0],p[2],hp49==1||hp49==2?0:.12f+.20f*sinf(y*3.14159f/720)));
 static SDL_Texture *backdrop=NULL;if(!backdrop)backdrop=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,420,350);
 if(backdrop){SDL_Texture *old=SDL_GetRenderTarget(r);if(SDL_SetRenderTarget(r,backdrop)==0){SDL_RenderSetLogicalSize(r,420,350);hpanel51(0,0,420,350,1,0);SDL_SetRenderTarget(r,old);SDL_RenderSetLogicalSize(r,1280,720);SDL_SetTextureBlendMode(backdrop,SDL_BLENDMODE_BLEND);SDL_SetTextureAlphaMod(backdrop,33);SDL_Rect dst={824,12,420,350};SDL_RenderCopy(r,backdrop,NULL,&dst);}}
 text(900,35,3,"QUICK THINGS",hblend49(p[0],p[3],.48f));rect(42,18,246,55,sel==7?p[2]:p[1]);if(sel==7)rect(42,18,3,55,p[4]);rect(57,44,20,3,p[4]);SDL_SetRenderDrawColor(r,(p[4]>>16)&255,(p[4]>>8)&255,p[4]&255,255);SDL_RenderDrawLine(r,57,45,67,35);SDL_RenderDrawLine(r,57,45,67,55);text(89,36,2,"MAIN MENU",p[4]);
 static const int rows[]={0,2,4,3,5};static const char *labels[]={"BOARD SIZE","DIFFICULTY","TIMER","FOUND THINGS"};
 for(int i=0;i<5;i++){int y=115+i*69;int active=sel==rows[i];int bg=active?hblend49(p[2],p[5],.23f):p[1];if(i==4){qaction69(y,active,0,p);continue;}rect(42,y,508,58,bg);if(active)rect(42,y,4,58,p[4]);text(62,y+20,2,labels[i],p[3]);switch(i){case 0:snprintf(q,sizeof q,"%d X %d",size,size);break;case 1:snprintf(q,sizeof q,"%s",names[diff]);break;case 2:snprintf(q,sizeof q,"%s",timed?"TIMED":"UNTIMED");break;default:snprintf(q,sizeof q,"%s",clear?"CLEAR":"FADE");}if(i==1)drawdiff97(335,y+12,diff,4,0,p,active);else text(411-(int)strlen(q)*6,y+20,2,q,p[4]);SDL_SetRenderDrawColor(r,(p[3]>>16)&255,(p[3]>>8)&255,p[3]&255,255);SDL_RenderDrawLine(r,310,y+29,320,y+19);SDL_RenderDrawLine(r,310,y+29,320,y+39);SDL_RenderDrawLine(r,530,y+29,520,y+19);SDL_RenderDrawLine(r,530,y+29,520,y+39);}
 qaction69(460,sel==6,1,p);rect(42,540,508,1,p[2]);qguide68(42,553,0,"KEYBOARD","ARROWS / ENTER / ESC",p[4]);qguide68(300,553,1,"MOUSE","CLICK TO SELECT",p[5]);if(SDL_GetNumTouchDevices()>0)qguide68(42,605,2,"TOUCH","TAP TO SELECT",p[4]);for(int j=0;j<SDL_NumJoysticks();j++)if(SDL_IsGameController(j)){qguide68(300,605,3,"GAMEPAD","D-PAD / A / B",0xa2e9ac);break;}
 qpreview64(&demo,size,diff,clear,timed,(SDL_Rect){604,165,632,356});const char *rules[]={"FIND MATCHING THINGS.",clear?"THINGS DISAPPEAR WHEN FOUND.":"THINGS FADE WHEN FOUND.",timed?"RACE THE CLOCK.":"PLAY AT YOUR PACE."};for(int j=0;j<3;j++)text(920-(int)strlen(rules[j])*6,590+j*23,2,rules[j],j==0?p[3]:p[4]);
}
