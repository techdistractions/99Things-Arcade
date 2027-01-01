#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
#include "game.h"
typedef unsigned Uint32;
static unsigned music_session;
static Uint32 SDL_GetTicks(void){return 12345;}
typedef struct {float x,y; Cell cell;} FallVisual165;
static FallVisual165 fv165[8][5];
static Uint32 ft165,fr165,seed165;
static int pause165;
static int difficulty166=1;
static const int gap166[]={150,130,112,100,90};
static const int rot166[]={1,2,3,4,4},style166[]={2,4,6,7,9};

static int target165,energy165,left165,cursor165;
static unsigned long long score165;
static unsigned groups165,found165;
static unsigned streak166,best166,perfect166,groupfault166,spawnwait166;
static Uint32 announce166;
static const char *levelname166[]={"A GENTLE BEGINNING","THINGS IN MOTION","PICKING UP PACE","THE GATHERING STORM","CONTROLLED CHAOS","A SEA OF THINGS","AGAINST THE CURRENT","THINGS GONE WILD","EYE OF THE STORM","TERMINAL VELOCITY"};
/* Independent Falling records and preferences. */
typedef struct { unsigned seed,diff,level,found,groups,perfect,streak,wrong,escapes; unsigned long long score,ms; char initials[4]; } FallRecord167;
static FallRecord167 records167[5][10];
static unsigned wrong167,escapes167; static double elapsed167;
static int saved167,choice167,config167,initial167,roomfall167,roomdiff167;
static char initials167[4]="AAA";
static const char *diffnames167[]={"EASY","NORMAL","TRICKY","TOUGH","INSANE"};
/* P168: separate lifetime ledger, committed once per actual session. */
typedef struct {unsigned long long games,ms,score,found,wrong,escapes,groups,perfect,bestscore,bestms; unsigned level,streak;} FallLife168;
static FallLife168 life168[5];
static int active168,committed168,lifeerror168,roompage168;
static FallLife168 checkpoint169; static Uint32 lastcheck169;
/* P172: snapshot and lifetime ledger share one atomic replacement. */
typedef struct { unsigned magic,seed,rng,diff,groups,found,streak,best,perfect,fault,wait,wrong,escapes; int target,energy,left,cursor; unsigned long long score; double elapsed; char initials[4]; FallVisual165 stream[8][5]; } FallResume172;
static FallResume172 snapshot172(void){FallResume172 v={0};v.magic=0x46313732;v.seed=seed165;v.rng=fr165;v.diff=difficulty166;v.groups=groups165;v.found=found165;v.streak=streak166;v.best=best166;v.perfect=perfect166;v.fault=groupfault166;v.wait=spawnwait166;v.wrong=wrong167;v.escapes=escapes167;v.target=target165;v.energy=energy165;v.left=left165;v.cursor=cursor165;v.score=score165;v.elapsed=elapsed167;memcpy(v.initials,initials167,4);memcpy(v.stream,fv165,sizeof v.stream);return v;}
static int valid172(const FallResume172 *v){if(v->magic!=0x46313732||v->diff>=5||v->target<0||v->target>=99||v->energy<=0||v->energy>100||v->left<1||v->left>5||v->cursor<0||v->cursor>=40||!isfinite(v->elapsed)||v->elapsed<0||v->elapsed>1e15||v->initials[3])return 0;for(int i=0;i<3;i++)if(v->initials[i]<'A'||v->initials[i]>'Z')return 0;for(int l=0;l<8;l++)for(int j=0;j<5;j++){const FallVisual165 *q=&v->stream[l][j];if(!isfinite(q->x)||!isfinite(q->y)||q->x<0||q->x>920||q->y< -2000||q->y>2000||q->cell.id<0||q->cell.id>=99||q->cell.rot<0||q->cell.style<0||q->cell.found<0||q->cell.found>1||q->cell.rot>=rot166[v->diff]||q->cell.style>=style166[v->diff])return 0;}return 1;}
static int atomic168(const char *path,const void *data,size_t n){char tmp[128];snprintf(tmp,sizeof tmp,"%s.tmp",path);FILE *f=fopen(tmp,"wb");if(!f)return 0;int ok=fwrite(data,1,n,f)==n;if(fflush(f))ok=0;if(fclose(f))ok=0;if(ok){
#ifdef _WIN32
ok=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
ok=rename(tmp,path)==0;
#endif
}if(!ok)remove(tmp);return ok;}
static unsigned checksum173(const void *p,size_t n){const unsigned char *b=p;unsigned h=2166136261u;while(n--)h=(h^*b++)*16777619u;return h;}
static int readlife173(FallLife168 a[5],FallResume172 *v,int *resume){unsigned char b[4+sizeof(FallLife168)*5+sizeof(FallResume172)+4];FILE *f=fopen("FALLLIFE168.DAT","rb");if(!f)return 0;size_t n=fread(b,1,sizeof b,f);int extra=fgetc(f);fclose(f);size_t base=4+sizeof(FallLife168)*5;unsigned m,h; if(extra!=EOF||n<base)return 0;memcpy(&m,b,4);if(m!=0x46313831)return 0;*resume=0;if(n==base+4||n==base+sizeof(*v)+4){memcpy(&h,b+n-4,4);if(h!=checksum173(b,n-4))return 0;n-=4;}if(n!=base&&n!=base+sizeof(*v))return 0;if(n>base){memcpy(v,b+base,sizeof *v);if(!valid172(v))return 0;*resume=1;}memcpy(a,b+4,sizeof(FallLife168)*5);return 1;}
static void lifeload168(void){FallLife168 a[5];FallResume172 v;int resume;if(readlife173(a,&v,&resume))memcpy(life168,a,sizeof a);}
static int lifecheckpoint169(int finish){if(!active168||committed168)return 1;FallLife168 a[5];memcpy(a,life168,sizeof a);FallLife168 *v=&a[difficulty166];v->games+=1-checkpoint169.games;v->ms+=(unsigned long long)elapsed167-checkpoint169.ms;v->score+=score165-checkpoint169.score;v->found+=found165-checkpoint169.found;v->wrong+=wrong167-checkpoint169.wrong;v->escapes+=escapes167-checkpoint169.escapes;v->groups+=groups165-checkpoint169.groups;v->perfect+=perfect166-checkpoint169.perfect;if(v->bestscore<score165)v->bestscore=score165;if(v->bestms<elapsed167)v->bestms=(unsigned long long)elapsed167;if(v->level<1+groups165/4)v->level=1+groups165/4;if(v->streak<best166)v->streak=best166;unsigned char b[4+sizeof a+sizeof(FallResume172)+4];unsigned m=0x46313831;memcpy(b,&m,4);memcpy(b+4,a,sizeof a);size_t n=4+sizeof a;if(!finish&&energy165){FallResume172 snap=snapshot172();memcpy(b+n,&snap,sizeof snap);n+=sizeof snap;}unsigned hash=checksum173(b,n);memcpy(b+n,&hash,4);n+=4;if(!atomic168("FALLLIFE168.DAT",b,n)){lifeerror168=1;return 0;}memcpy(life168,a,sizeof a);checkpoint169.games=1;checkpoint169.ms=(unsigned long long)elapsed167;checkpoint169.score=score165;checkpoint169.found=found165;checkpoint169.wrong=wrong167;checkpoint169.escapes=escapes167;checkpoint169.groups=groups165;checkpoint169.perfect=perfect166;committed168=finish;lifeerror168=0;return 1;}
static int lifefinish168(void){return lifecheckpoint169(1);}
static int restore172(void){FallResume172 v;FallLife168 a[5];int resume;if(!readlife173(a,&v,&resume)||!resume)return 0;memcpy(life168,a,sizeof a);seed165=v.seed;fr165=v.rng;difficulty166=v.diff;groups165=v.groups;found165=v.found;streak166=v.streak;best166=v.best;perfect166=v.perfect;groupfault166=v.fault;spawnwait166=v.wait;wrong167=v.wrong;escapes167=v.escapes;target165=v.target;energy165=v.energy;left165=v.left;cursor165=v.cursor;score165=v.score;elapsed167=v.elapsed;memcpy(initials167,v.initials,4);memcpy(fv165,v.stream,sizeof fv165);memset(&checkpoint169,0,sizeof checkpoint169);checkpoint169.games=1;checkpoint169.ms=(unsigned long long)elapsed167;checkpoint169.score=score165;checkpoint169.found=found165;checkpoint169.wrong=wrong167;checkpoint169.escapes=escapes167;checkpoint169.groups=groups165;checkpoint169.perfect=perfect166;active168=1;committed168=0;saved167=0;config167=0;pause165=1;choice167=0;ft165=lastcheck169=SDL_GetTicks();announce166=ft165-10000;music_session++;return 1;}
static int park172(void){if(!active168||committed168)return 1;if(!energy165)return lifefinish168();if(!lifecheckpoint169(0))return 0;active168=0;return 1;}
int main(void){active168=1;energy165=80;left165=3;target165=7;seed165=123;fr165=456;found165=12;score165=1200;elapsed167=5000;fv165[0][0].y=123.5f;assert(lifecheckpoint169(0));assert(lifecheckpoint169(0));assert(life168[1].games==1);assert(mkdir("FALLLIFE168.DAT.tmp",0700)==0);found165++;assert(!lifecheckpoint169(0));assert(checkpoint169.found==12);rmdir("FALLLIFE168.DAT.tmp");active168=0;memset(life168,0,sizeof life168);assert(restore172());assert(found165==12&&fr165==456&&fv165[0][0].y==123.5f&&pause165);found165++;assert(park172());assert(restore172());assert(life168[1].games==1&&life168[1].found==13);FILE *f=fopen("FALLLIFE168.DAT","r+b");assert(f);assert(fseek(f,20,SEEK_SET)==0);int c=fgetc(f);assert(fseek(f,20,SEEK_SET)==0);fputc(c^1,f);fclose(f);assert(!restore172());assert(lifecheckpoint169(0));assert(restore172());assert(lifefinish168());assert(!restore172());assert(life168[1].found==13);puts("snapshot, failed write, restore, delta, finish passed");return 0;}
