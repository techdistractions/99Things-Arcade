/* Quick-only presentation. Gameplay state remains authoritative. */
typedef struct {Cell c; int index,kind; Uint32 at; int board;} QFlight;
static QFlight qf62[396]; static int qn62; static unsigned qseed62;
static int qbad63=-1,qalready63,qstreak63;static Uint32 qbadtime63;
static void qmiss63(int index,int already){if(mode!=0)return;qbad63=index;qalready63=already;qbadtime63=SDL_GetTicks();qstreak63=0;}
static void qreset62(void){qn62=0;qbad63=-1;qstreak63=0;qseed62=classic_seed^0x9e3779b9u;}
static void qcollect62(Cell c,int index){if((mode!=0&&mode!=1)||qn62>=396)return;qstreak63++;qseed62=qseed62*1664525u+1013904223u;qf62[qn62++]=(QFlight){c,index,(int)(qseed62%6),SDL_GetTicks(),g.board};}
static void qc62(int x,int y,int z,const char*s,int col){text(x-(int)strlen(s)*3*z,y,z,s,col);}
static void qrender64(const Game *state,int difficulty,const QFlight *flights,int count,Uint32 now,Uint32 seconds,int cursorVisible,int bad,int already,Uint32 badtime,int streak,int complete){const int*p=hpal[hp49];char b[80];int s=(630/state->h),n=state->w*state->h;int accent=p[4],fg=p[3],mut=hblend49(fg,p[1],.38f);float pulse=0;int arrived=0;
 for(int y=0;y<720;y+=4)rect(0,y,1280,4,hblend49(p[0],p[1],.35f*y/720));
 snprintf(b,sizeof b,"QUICK THINGS / %d X %d / %s",state->w,state->h,names[difficulty]);text(22,14,2,b,mut);
 for(int i=0;i<n;i++){Cell c=state->c[0][i];int x=(20+(820-state->w*s)/2)+i%state->w*s,y=55+i/state->w*s;rect(x,y,s-3,s-3,p[1]);rect(x+2,y+2,s-7,1,p[2]);if(!c.found)icon(x+5,y+5,s-13,c);else if(!state->clear){rect(x+2,y+2,s-7,s-7,p[0]);quickfade57(x+5,y+5,s-13,c);}if(i==bad&&now-badtime<450){rect(x,y,s-3,3,0xff5555);rect(x,y+s-6,s-3,3,0xff5555);rect(x,y,3,s-3,0xff5555);rect(x+s-6,y,3,s-3,0xff5555);}if(i==state->cursor&&cursorVisible){int l=s/4;rect(x,y,l,3,accent);rect(x,y,3,l,accent);rect(x+s-3-l,y,l,3,accent);rect(x+s-6,y,3,l,accent);rect(x,y+s-6,l,3,accent);rect(x,y+s-3-l,3,l,accent);rect(x+s-3-l,y+s-6,l,3,accent);rect(x+s-6,y+s-3-l,3,l,accent);}}
 for(int y=48;y<699;y+=3)rect(865,y,395,3,hblend49(p[1],p[0],.45f*(y-48)/651));rect(865,48,395,2,p[2]);rect(865,48,2,651,p[2]);
 for(int i=0;i<count;i++){float t=(now-flights[i].at)/400.f;if(!ha49||t>=1){arrived++;if(ha49&&t<1.6f)pulse=fmaxf(pulse,1-(t-1)/.6f);}}
 qc62(1062,65,2,"FIND THIS THING",mut);if(!state->done){float a=ha49?5*sinf(now*.002f):0;int z=155+(int)(pulse*12);icon_angle(1062-z/2,91,z,(Cell){state->target,0,0,0},a);qc62(1062,257,strlen(targetname(state->target))>20?2:3,targetname(state->target),fg);}else qc62(1062,160,4,"ALL FOUND!",accent);
 snprintf(b,sizeof b,"%d MORE TO FIND",state->left);qc62(1062,295,2,b,accent);rect(888,327,348,2,p[2]);
 int cx=962,cy=411;progress149(cx,cy,59,7,n?arrived/(float)n:0,accent,p[2],n);
 snprintf(b,sizeof b,"%d",arrived);qc62(cx,390,4,b,fg);snprintf(b,sizeof b,"OF %d",n);qc62(cx,427,2,b,mut);qc62(cx,481,2,"COLLECTED",mut);
 unsigned sec=seconds;qc62(1144,349,2,"TIME",mut);if(state->timed)snprintf(b,sizeof b,"%u:%02u",sec/60,sec%60);else strcpy(b,"UNTIMED");qc62(1144,377,state->timed?4:2,b,accent);qc62(1144,431,2,"MISSES",mut);snprintf(b,sizeof b,"%d",state->miss);qc62(1144,455,3,b,state->miss?p[5]:fg);
 rect(888,516,348,105,p[0]);text(900,527,2,"RECENTLY FOUND",mut);int first=arrived>6?arrived-6:0;for(int i=first;i<arrived;i++)icon(900+(i-first)*54,552,49,flights[i].c);qc62(1062,660,3,"PAUSE",fg);
 if(ha49)for(int i=0;i<count;i++){const QFlight*f=&flights[i];float t=(now-f->at)/400.f;if(t>=1)continue;float u=t*t*(3-2*t);float x=(20+(820-state->w*s)/2)+f->index%state->w*s+s*.5f,y=55+f->index/state->w*s+s*.5f;float xx=x+(1062-x)*u,yy=y+(170-y)*u-sinf(t*3.14159f)*(f->kind==3?100:48);float z=(s-13)*(1-u)+42*u;float angle=f->c.rot*90+(f->kind==1?360:f->kind==4?180:20)*sinf(t*3.14159f);if(f->kind==4)z*=.3f+.7f*fabsf(cosf(t*6.283f));if(f->kind==2||f->kind==5)for(int j=0;j<12;j++){float a=j*.5236f;float rad=t*s*.8f;rect(x+cosf(a)*rad,y+sinf(a)*rad,3,3,j%2?accent:fg);}icon_angle(xx-z/2,yy-z/2,z,f->c,angle);}
 if(streak>=3&&count>=3&&ha49&&now-flights[count-1].at<650&&flights[count-1].at-flights[count-3].at<1800){qc62(1062,635,2,"QUICK STREAK!",accent);}
 if(bad>=0&&now-badtime<850)qc62(1062,635,2,already?"ALREADY FOUND!":"WRONG THING!",0xff7777);
 if(complete&&(!ha49||arrived==count)){rect(240,245,800,220,p[0]);qc62(640,285,6,"COMPLETE!",accent);qc62(640,390,3,"PRESS A OR TAP",fg);}
}

static void quickgame62(void){Uint32 now=SDL_GetTicks();qrender64(&g,diff,qf62,qn62,now,(screen==4?elapsed:now-begun)/1000,!touch,qbad63,qalready63,qbadtime63,qstreak63,screen==4);}
typedef struct {Game g; QFlight f[396]; int n,size,diff,clear,timed; Uint32 seen,tick,start,seed;} QDemo64;
static void qpreview64(QDemo64*d,int size,int difficulty,int clear,int timed,SDL_Rect dst){
 Uint32 now=wall_ticks(); if(!d->seen||now-d->seen>3000||d->size!=size||d->diff!=difficulty||d->clear!=clear||d->timed!=timed||(d->g.done&&now-d->tick>1600)){start(&d->g,size,1,difficulty,++d->seed);d->g.clear=clear;d->g.timed=timed;d->size=size;d->diff=difficulty;d->clear=clear;d->timed=timed;d->n=0;d->start=d->tick=now;}d->seen=now;
 if(!d->g.done){int goal=0;for(int i=0;i<size*size;i++)if(!d->g.c[0][i].found&&d->g.c[0][i].id==d->g.target){goal=i;break;}if(ha49&&now-d->tick>900){Cell c=d->g.c[0][goal];if(pick(&d->g,goal)>0&&d->n<49){int k=d->n++;d->f[k]=(QFlight){c,goal,k%6,now};}d->tick=now;}d->g.cursor=goal;}
 static SDL_Texture *tex;if(!tex)tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,1280,720);if(!tex)return;SDL_Texture*old=SDL_GetRenderTarget(r);int lw,lh;SDL_RenderGetLogicalSize(r,&lw,&lh);SDL_Rect clip;SDL_RenderGetClipRect(r,&clip);SDL_bool clipped=SDL_RenderIsClipEnabled(r);if(SDL_SetRenderTarget(r,tex))return;SDL_RenderSetLogicalSize(r,1280,720);SDL_RenderSetClipRect(r,NULL);qrender64(&d->g,difficulty,d->f,d->n,now,(now-d->start)/1000,1,-1,0,0,d->n,0);SDL_SetRenderTarget(r,old);SDL_RenderSetLogicalSize(r,lw,lh);SDL_RenderSetClipRect(r,clipped?&clip:NULL);SDL_RenderCopy(r,tex,NULL,&dst);
}
