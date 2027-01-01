#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <string.h>
typedef struct {int id,rot,style,found;} Cell; typedef struct {float x,y;Cell cell;} FallVisual165; static FallVisual165 fv165[8][8]; static float sizes182[160],fade182[160],birth183[160],refill179; static FallVisual165 field183[160]; static int old183=0,new184=1; static int count182,scatter182=1,difficulty166,target165,left165,energy165; static unsigned groups165,fr165,groupfault166,spawnwait166,escapes167,streak166; static void au_play(int a,int b){}
static unsigned fallrand165(void){fr165=fr165*1664525u+1013904223u;return fr165>>8;}
static unsigned level182(void){return scatter182?(difficulty166==3?10:difficulty166==2?5:0)+groups165/4:1+groups165/4;}
static int density182(unsigned lv){return old183?32+(lv>16?16:lv)*2:new184?(lv<5?55+4*lv:lv<10?75+5*(lv-5):100+2*(lv>20?10:lv-10)):45+3*(lv>15?15:lv);}
static int styles182(unsigned lv){return lv>=12?9:1+lv*2/3;}
static int rotations182(unsigned lv){return lv>=9?4:1+lv/3;}
static float speed182(unsigned lv){return 122.f*fminf(old183?10.f:12.f,2.31f*powf(old183?1.07f:1.084472f,lv>100?100:lv))/60.f;}
static FallVisual165 *object182(int i){return old183?&fv165[i/8][i%8]:&field183[i];}
static int place184(int i,int initial){
 unsigned lv=level182();float gap=lv<5?2:lv<10?0:-8;float sz=(lv<5?48:lv<10?43:37)+fallrand165()%19;
 float bx=0,by=0,best=-1001; sizes182[i]=0;
 for(int a=0;a<1200;a++){
 float x=82+fallrand165()%(unsigned)(656-sz),y=20+fallrand165()%(unsigned)((initial?590:490)-sz);float clearance=1000;int ok=1;
 for(int k=0;k<count182;k++)if(k!=i&&sizes182[k]>0){FallVisual165*q=object182(k);float z=sizes182[k];float dx=fmaxf(q->x-x-sz,x-q->x-z),dy=fmaxf(q->y-y-sz,y-q->y-z);float sep=fmaxf(dx,dy);if(sep<gap){ok=0;break;}if(sep<clearance)clearance=sep;}
 if(ok&&clearance>best){best=clearance;bx=x;by=y;}if(best>=12|| (best>=0&&a>=100))break;
 }
 if(best<-1000){ /* negative clearance is permitted only for tough; retry next frame */ return 0; }
 FallVisual165*v=object182(i);v->x=bx;v->y=by;sizes182[i]=sz;fade182[i]=0;birth183[i]=initial?1:0;
 unsigned id=fallrand165()%99;if(id==target165&&by+sz>=510)id=(id+1)%99;unsigned rot=fallrand165()%rotations182(lv),style=fallrand165()%styles182(lv);v->cell=(Cell){id,rot,style,0};return 1;
}
static int place183(int i,int initial){
 if(new184)return place184(i,initial);
 unsigned lv=level182(); float gap=lv<5?5:lv<10?3:1; float sz= (lv<5?48:lv<10?43:37)+fallrand165()%19;
 FallVisual165 *v=object182(i); sizes182[i]=0;
 for(int a=0;a<900;a++){
  if(a==450)sz=lv<5?42:lv<10?36:30;
  float x=82+fallrand165()%(unsigned)(656-sz), y=20+fallrand165()%(unsigned)((initial?590:490)-sz);
  int ok=1;for(int k=0;k<count182;k++)if(k!=i&&sizes182[k]>0){FallVisual165 *q=object182(k);float z=sizes182[k];if(x<q->x+z+gap&&x+sz+gap>q->x&&y<q->y+z+gap&&y+sz+gap>q->y){ok=0;break;}}
  if(!ok)continue;
  v->x=x;v->y=y;sizes182[i]=sz;fade182[i]=0;birth183[i]=initial?1:0;
  unsigned id=fallrand165()%99;if(id==target165&&y+sz>=510)id=(id+1)%99;
  unsigned rot=fallrand165()%rotations182(lv),style=fallrand165()%styles182(lv);v->cell=(Cell){id,rot,style,0};return 1;
 }return 0;
}
static int place182(int i,int initial){if(!old183)return place183(i,initial);FallVisual165 *v=object182(i);float sz=48+fallrand165()%27;float top=20;for(int k=0;k<count182;k++)if(k!=i&&sizes182[k]>0&&object182(k)->y<top)top=object182(k)->y;for(int attempt=0;attempt<240;attempt++){float x=82+fallrand165()%(unsigned)(656-sz),y=initial?20+fallrand165()% (unsigned)(590-sz):top-sz-8+(int)(fallrand165()%100)-50;int ok=1;for(int k=0;k<count182;k++)if(k!=i&&sizes182[k]>0){FallVisual165 *q=object182(k);float z=sizes182[k];if(x<q->x+z+6&&x+sz+6>q->x&&y<q->y+z+6&&y+sz+6>q->y){ok=0;break;}}if(ok){v->x=x;v->y=y;goto placed;}}v->x=82+fallrand165()%(unsigned)(656-sz);v->y=top-sz-8;placed: sizes182[i]=sz;fade182[i]=0;unsigned id=fallrand165()%99,rot=fallrand165()%rotations182(level182()),style=fallrand165()%styles182(level182());v->cell=(Cell){id,rot,style,0};return 1;}
static void target182(void){int bad[99]={0};for(int i=0;i<count182;i++){FallVisual165 *v=object182(i);if(sizes182[i]>0&&v->y+sizes182[i]>=510)bad[v->cell.id]=1;}bad[target165]=1;int n=fallrand165()%99;while(bad[n])n=(n+1)%99;target165=n;left165=5;groupfault166=spawnwait166=0;refill179=0;}
static void step183(float dt){
 if(dt<=0)return;unsigned lv=level182();float dy=dt*speed182(lv);int visible=0;
 for(int i=0;i<count182;i++)if(sizes182[i]>0){FallVisual165 *v=object182(i);v->y+=dy;birth183[i]=fminf(1,birth183[i]+dt*3);if(v->cell.found)fade182[i]+=dt;
 if(v->y>=610){if(v->cell.id==target165&&!v->cell.found){escapes167++;groupfault166=1;streak166=0;energy165=energy165>12?energy165-12:0;au_play(99,0);}sizes182[i]=0;}
 else if(lv<5&&v->cell.found&&fade182[i]>=.25f)sizes182[i]=0;
 else if(new184?(v->y>=20&&v->y+sizes182[i]<=610):v->y+sizes182[i]>20)visible++;
 }
 if(!energy165)return;int desired=density182(lv);if(count182<desired+(new184?24:0))count182=desired+(new184?24:0);
 int tries=0;for(int i=0;i<count182&&visible<desired;i++)if(sizes182[i]==0){if(place183(i,0))visible++;else if(new184&&++tries>=2)break;}
 int pending=0,safe=0,candidates[160],n=0;for(int i=0;i<count182;i++)if(sizes182[i]>0){FallVisual165 *v=object182(i);if(!v->cell.found&&v->cell.id==target165){pending++;if(v->y>=20&&v->y+sizes182[i]<510)safe++;}else if(!v->cell.found&&v->y>=20&&v->y+sizes182[i]<390)candidates[n++]=i;}
 refill179+=dt;if(n&&pending<left165&&refill179>=(safe?1.5f:.25f)){object182(candidates[fallrand165()%n])->cell.id=target165;refill179=0;}
}
static void step182(float dt){if(!old183){step183(dt);return;}if(dt<=0)return;float dy=dt*speed182(level182());for(int i=0;i<count182;i++){FallVisual165 *v=object182(i);v->y+=dy;if(v->cell.found)fade182[i]+=dt;}for(int i=0;i<count182&&energy165;i++){FallVisual165 *v=object182(i);if(v->y>=610){if(v->cell.id==target165&&!v->cell.found){escapes167++;groupfault166=1;streak166=0;energy165=energy165>12?energy165-12:0;au_play(99,0);}place182(i,0);}}if(!energy165)return;while(count182<density182(level182())){int i=count182++;place182(i,0);}refill179+=dt;int pending=0,visible=0;for(int i=0;i<count182;i++){FallVisual165 *v=object182(i);if(v->cell.id==target165&&!v->cell.found){pending++;if(v->y>=20&&v->y+sizes182[i]<510)visible++;}}if(pending<left165&&refill179>=(visible?4.f:.6f)){int candidates[64],n=0;for(int i=0;i<count182;i++){FallVisual165 *v=object182(i);if(!v->cell.found&&v->cell.id!=target165&&v->y>=20&&v->y+sizes182[i]<390)candidates[n++]=i;}if(n){object182(candidates[fallrand165()%n])->cell.id=target165;refill179=0;}}}
int main(void){int min[3]={999,999,999};for(int d=0;d<3;d++)for(unsigned seed=1;seed<=8;seed++){difficulty166=(int[]){0,2,3}[d];groups165=0;fr165=seed;target165=0;energy165=100;memset(sizes182,0,sizeof sizes182);count182=density182(level182());for(int i=0;i<count182;i++)place182(i,1);target182();for(int t=0;t<400;t++){energy165=100;step182(.1f);int visible=0;for(int i=0;i<count182;i++)if(sizes182[i]>0){FallVisual165 *v=object182(i);if(v->y>=20&&v->y+sizes182[i]<=610)visible++;if(t%10==0&&v->cell.id==target165&&!v->cell.found&&v->y+sizes182[i]<510){v->cell.found=1;if(!--left165){target182();for(int j=0;j<count182;j++)assert(!sizes182[j]||object182(j)->cell.id!=target165||object182(j)->y+sizes182[j]<510);}}}if(visible<min[d])min[d]=visible;}}printf("24 seeds, 9600 steps; minimum visible %d/%d/%d\n",min[0],min[1],min[2]);}