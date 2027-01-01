#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
typedef unsigned Uint32;
static unsigned difficulty166,found165,wrong167,escapes167,groups165,perfect166,best166;
static unsigned long long score165;
static double elapsed167;
typedef struct {unsigned long long games,ms,score,found,wrong,escapes,groups,perfect,bestscore,bestms; unsigned level,streak;} FallLife168;
static FallLife168 life168[5];
static int active168,committed168,lifeerror168,roompage168;
static FallLife168 checkpoint169; static Uint32 lastcheck169;
static int atomic168(const char *path,const void *data,size_t n){char tmp[128];snprintf(tmp,sizeof tmp,"%s.tmp",path);FILE *f=fopen(tmp,"wb");if(!f)return 0;int ok=fwrite(data,1,n,f)==n;if(fflush(f))ok=0;if(fclose(f))ok=0;if(ok){
#ifdef _WIN32
ok=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
ok=rename(tmp,path)==0;
#endif
}if(!ok)remove(tmp);return ok;}
static void lifeload168(void){FILE *f=fopen("FALLLIFE168.DAT","rb");if(f){FallLife168 a[5];unsigned m;if(fread(&m,4,1,f)==1&&m==0x46313831&&fread(a,sizeof a,1,f)==1)memcpy(life168,a,sizeof a);fclose(f);}}
static int lifecheckpoint169(int finish){if(!active168||committed168)return 1;FallLife168 a[5];memcpy(a,life168,sizeof a);FallLife168 *v=&a[difficulty166];v->games+=1-checkpoint169.games;v->ms+=(unsigned long long)elapsed167-checkpoint169.ms;v->score+=score165-checkpoint169.score;v->found+=found165-checkpoint169.found;v->wrong+=wrong167-checkpoint169.wrong;v->escapes+=escapes167-checkpoint169.escapes;v->groups+=groups165-checkpoint169.groups;v->perfect+=perfect166-checkpoint169.perfect;if(v->bestscore<score165)v->bestscore=score165;if(v->bestms<elapsed167)v->bestms=(unsigned long long)elapsed167;if(v->level<1+groups165/4)v->level=1+groups165/4;if(v->streak<best166)v->streak=best166;unsigned char b[4+sizeof a];unsigned m=0x46313831;memcpy(b,&m,4);memcpy(b+4,a,sizeof a);if(!atomic168("FALLLIFE168.DAT",b,sizeof b)){lifeerror168=1;return 0;}memcpy(life168,a,sizeof a);checkpoint169.games=1;checkpoint169.ms=(unsigned long long)elapsed167;checkpoint169.score=score165;checkpoint169.found=found165;checkpoint169.wrong=wrong167;checkpoint169.escapes=escapes167;checkpoint169.groups=groups165;checkpoint169.perfect=perfect166;committed168=finish;lifeerror168=0;return 1;}
static int lifefinish168(void){return lifecheckpoint169(1);}

int main(void){remove("FALLLIFE168.DAT");active168=1;found165=100;score165=10000;elapsed167=5000;groups165=4;perfect166=5;best166=10;assert(lifecheckpoint169(0));assert(lifecheckpoint169(0));assert(life168[0].games==1&&life168[0].found==100&&life168[0].ms==5000);found165++;elapsed167+=1000;assert(lifefinish168());assert(lifefinish168());memset(life168,0,sizeof life168);lifeload168();assert(life168[0].found==101&&life168[0].games==1&&life168[0].ms==6000&&life168[0].level==2);remove("FALLLIFE168.DAT");puts("Checkpoint delta, repeated finish and disk reload passed");return 0;}
