/* P097 shared difficulty indicator and independent menu preferences. */
static int dp97[3]={1,1,1};
static int clamp97(int d,int mode){return d<0?0:d>(mode==0?3:4)?(mode==0?3:4):d;}
static void prefs97(int save){
 char *b=SDL_GetBasePath(),path[1024];snprintf(path,sizeof path,"%sDIFFICULTY97.DAT",b?b:"");SDL_free(b);
 FILE*f=fopen(path,save?"wb":"rb");if(!f)return;
 if(save)fwrite(dp97,sizeof(int),3,f);else {int v[3];if(fread(v,sizeof(int),3,f)==3)for(int i=0;i<3;i++)dp97[i]=clamp97(v[i],i);}
 fclose(f);
}
static void set97(int mode,int d){d=clamp97(d,mode);if(dp97[mode]!=d){dp97[mode]=d;prefs97(1);}}
static void drawdiff97(int x,int y,int d,int count,int mode,const int*p,int active){
 static const int ids[]={4,50,56,97,82},cols[]={0x76d6a0,0x65dce5,0xeed36b,0xf29b58,0xf05c70};
 static float fill[3];static Uint32 last[3];static int init[3];
 if(mode!=2&&modified98(d,clear,timed)){icon_angle(x,y,32,(Cell){54,0,0,0},0);text(x+40,y+1,2,"CUSTOM",p[3]);for(int i=0;i<count;i++)rect(x+40+i*25,y+23,21,5,0x888888);return;}d=clamp97(d,mode);int level=(mode==2&&count==3&&d==3)?3:d+1;Uint32 now=SDL_GetTicks();
 if(!init[mode]||!ha49||now-last[mode]>500){fill[mode]=level;init[mode]=1;}
 else {float step=(now-last[mode])*.012f;float delta=level-fill[mode];fill[mode]+=fmaxf(-step,fminf(step,delta));}
 last[mode]=now;
 int c=hp49==0?cols[d]:p[4];float angle=active&&ha49?5*sinf(now*.004f):0;
 icon_angle(x,y,32,(Cell){ids[d],0,0,0},angle);
 text(x+40,y+1,2,names[d],c);
 for(int i=0;i<count;i++){int xx=x+40+i*25;rect(xx,y+23,21,5,hblend49(p[1],p[3],.22f));int n=(int)(21*fmaxf(0,fminf(1,fill[mode]-i)));if(n)rect(xx,y+23,n,5,c);}
}
