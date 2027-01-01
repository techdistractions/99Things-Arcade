/* P186: mode selection and contextual Endless checkpoint management. */
static int confirm106,choice106;
static int diff195(int d){return d<=0?0:d==1?1:3;}
static int step195(int d,int delta){int i=diff195(d);i=i==3?2:i;return (int[]){0,1,3}[(i+delta+3)%3];}
static void matchback186(void){if(confirm106==2){confirm106=1;choice106=1;}else if(confirm106){confirm106=0;}else screen=7;}
static void matchnew186(int k){mdiff=diff195(mdiff);mode=2;custommatch94=0;mchallenge=!k;puzzle191=2;mseed=freshseed93();launchmatch();if(screen==6)confirm106=0;}
static void matchplay94(int k){if(k==1&&has100()){confirm106=1;choice106=0;return;}matchnew186(k);}
static void matchchoose186(void){if(confirm106==1){if(choice106==0){if(resume100())confirm106=0;}else if(choice106==1){confirm106=2;choice106=0;}else confirm106=0;}else if(confirm106==2){if(choice106==1)matchnew186(1);else matchback186();}}
static void matchaction94(int a){if(confirm106){int n=confirm106==1?3:2;if(a>=1&&a<=4)choice106=(choice106+((a==1||a==4)?n-1:1))%n;else if(a==0)matchchoose186();return;}if(a==1){msel=msel==2?3:msel==3?0:2;return;}if(a==3){msel=msel==3?2:msel==2?0:3;return;}if(a==2||a==4){if(msel<2)msel=1-msel;else if(msel==2){mdiff=step195(mdiff,a==2?1:-1);set97(2,mdiff);}return;}if(a==0){if(msel<2)matchplay94(msel);else if(msel==2){mdiff=step195(mdiff,1);set97(2,mdiff);}else screen=7;}}
static void matchclick94(int x,int y){if(confirm106){int n=confirm106==1?3:2;for(int i=0;i<n;i++)if(x>=390&&x<890&&y>=310+i*72&&y<368+i*72){choice106=i;matchchoose186();return;}return;}if(x>=42&&x<330&&y>=18&&y<73){screen=7;return;}if(x>=42&&x<1240&&y>=95&&y<190){msel=2;matchaction94(x<640?4:2);return;}if(y>=215&&y<665&&x>=42&&x<1240&&(x<632||x>=650)){msel=x>=650;matchplay94(msel);}}
/* Independent tutorial: same verified cascade, distinct objective lifecycle. */
static unsigned matchtutorial192(int x,int k,int active,const int*p){
 static Uint32 last[2],elapsed[2]; Uint32 now=wall_ticks();
 if(!last[k]||now-last[k]>300)elapsed[k]=0;
 else if(active&&ha49&&!confirm106)elapsed[k]+=now-last[k];
 last[k]=now; unsigned t=elapsed[k]%23500;
 int board=0,a=-1,b=-1,drop=-1,cleared=0; unsigned mask=0;float u=0,shrink=1;
 const char *caption=k?"COLLECT THINGS WITHOUT A MOVE LIMIT":"COLLECT ALL THREE OBJECTIVES";
 if(t>=2500&&t<4700){a=15;b=16;u=fmaxf(0,(t-4000)/700.f);caption="SWAP TWO NEIGHBOURING THINGS";}
 else if(t>=4700&&t<6600){board=1;mask=57344;shrink=1-fmaxf(0,(t-5900)/700.f);caption="MATCH 3 TO COLLECT";}
 else if(t>=6600&&t<8500){board=2;drop=0;u=fmaxf(0,(t-7400)/1100.f);cleared=1;caption="FIRST OBJECTIVE COMPLETE";}
 else if(t>=8500&&t<10400){board=2;mask=532608;shrink=1-fmaxf(0,(t-9700)/700.f);cleared=1;caption="CHAIN REACTION";}
 else if(t>=10400&&t<12600){board=3;drop=1;u=fmaxf(0,(t-11200)/1400.f);cleared=2;caption="SECOND OBJECTIVE COMPLETE";}
 else if(t>=12600&&t<14500){board=3;mask=3670016;shrink=1-fmaxf(0,(t-13800)/700.f);cleared=2;caption="FINAL CASCADE";}
 else if(t>=14500&&t<16400){board=4;drop=2;u=fmaxf(0,(t-15300)/1100.f);cleared=3;caption="THIRD OBJECTIVE COMPLETE";}
 else if(t>=16400){board=4;cleared=3;caption=k?(t<19000?"ALL THREE OBJECTIVES COMPLETE":"NEW OBJECTIVES KEEP COMING"):"PUZZLE COMPLETE - MOVES TO SPARE";}
 if(k){if(t>=6600&&t<8500)caption=t<7400?"OBJECTIVE COMPLETE":"NEW TARGET APPEARS";else if(t>=10400&&t<12600)caption=t<11200?"OBJECTIVE COMPLETE":"NEW TARGET APPEARS";else if(t>=14500&&t<16400)caption=t<15300?"OBJECTIVE COMPLETE":"NEW TARGET APPEARS";else if(t>=16400)caption="KEEP COLLECTING - NO MOVE LIMIT";}
 u=u*u*(3-2*u);int bx=x+20,by=290;SDL_Rect clip={bx,by,372,208},oldclip;SDL_RenderGetClipRect(r,&oldclip);SDL_bool was=SDL_RenderIsClipEnabled(r);SDL_RenderSetClipRect(r,&clip);
 for(int i=0;i<24;i++){int xx=bx+i%6*62,yy=by+i/6*52;rect(xx+1,yy+1,60,50,p[0]);if(i==a||i==b||((mask>>i)&1)){rect(xx+1,yy+1,60,50,p[4]);rect(xx+4,yy+4,54,44,p[0]);}}
 for(int i=0;i<24;i++){float xx=i%6,yy=i/6;if(i==a||i==b){int j=i==a?b:a;xx+=(j%6-xx)*u;yy+=(j/6-yy)*u;}if(drop>=0)yy=origin188[drop][i]+(yy-origin188[drop][i])*u;float sz=44*((mask>>i)&1?shrink:1);if(sz>0)icon_angle(bx+xx*62+(62-sz)/2,by+yy*52+(52-sz)/2,sz,(Cell){(int[]){13,25,37,51,93}[demo188[board][i]],0,0,0},0);}
 SDL_RenderSetClipRect(r,was?&oldclip:NULL);
 for(int i=0;i<3;i++){
 int yy=by+i*48; unsigned complete=(unsigned[]){6600,10400,14500}[i];
 int renew=k&&t>=complete+800,done=i<cleared&&!renew;
 int id=renew?(int[]){37,93,51}[i]:(int[]){51,25,13}[i];
 float scale=1; if(renew&&t<complete+1200)scale=.65f+.35f*(t-complete-800)/400.f;
 rect(x+405,yy,165,44,p[2]);icon(x+410+(int)(19*(1-scale)),yy+3+(int)(19*(1-scale)),(int)(38*scale),(Cell){id,0,0,0});
 text(x+455,yy+12,2,done?"DONE":renew?"4":"3",done?0x79d8ad:p[3]);}

 text(x+405,by+154,2,k?"NO LIMIT":"MOVES LEFT",p[4]);if(!k)text(x+405,by+178,3,t<4700?"4":"3",p[3]);
 text(x+18,520,2,caption,p[3]);text(x+18,555,2,k?"UNLIMITED MOVES":"THREE OBJECTIVES / LIMITED MOVES",p[4]);
 /* Fade the whole demonstration at reset, not the card or its selection border. */
 if(ha49&&active&&t>=23000){float alpha=(t-23000)/500.f;SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderDrawColor(r,(p[1]>>16)&255,(p[1]>>8)&255,p[1]&255,(Uint8)(alpha*255));SDL_Rect z={x+15,285,560,295};SDL_RenderFillRect(r,&z);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);}
 return t;
}
static void matchdraw94(void){mdiff=diff195(mdiff);const int*p=hpal[hp49];rect(0,0,1280,720,p[0]);rect(42,18,288,55,msel==3?p[2]:p[1]);text(58,37,2,"< BACK TO MENU",p[4]);text(480,32,4,"MATCH THINGS",p[3]);text(480,70,2,"SWAP, LINE UP 3+ TO COLLECT",p[4]);rect(42,95,1198,95,msel==2?p[2]:p[1]);text(64,130,3,"DIFFICULTY",p[3]);text(450,130,3,"<",p[4]);drawdiff97(535,123,mdiff,3,2,p,msel==2);text(790,130,3,">",p[4]);for(int k=0;k<2;k++){int x=42+k*608,active=msel==k||(msel>=2&&k==0);rect(x,215,590,450,active?p[4]:p[1]);rect(x+3,218,584,444,p[1]);text(x+18,238,3,k?"ENDLESS":"SINGLE PUZZLE",p[4]);unsigned phase=matchtutorial192(x,k,active,p);rect(x+18,600,554,48,active?p[2]:p[0]);text(x+35,616,2,"> SELECT",p[4]);fadecard149(0,k,active,ha49,x,215,590,450,p[0],hp49+16*pack+64*mdiff+1024*(int)(factor130()*100)+0x100000+phase*65536u); }if(confirm106){rect(350,220,580,330,p[4]);rect(354,224,572,322,p[0]);text(390,245,3,confirm106==1?"ENDLESS":"REPLACE SAVED GAME?",p[3]);const char* opts1[]={"RESUME GAME","START NEW GAME","CANCEL"};const char* opts2[]={"CANCEL","START NEW GAME"};int n=confirm106==1?3:2;for(int i=0;i<n;i++){rect(390,310+i*72,500,58,choice106==i?p[2]:p[1]);text(410,329+i*72,3,confirm106==1?opts1[i]:opts2[i],p[4]);}}}
