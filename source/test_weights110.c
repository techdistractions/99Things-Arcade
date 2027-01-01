#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "select102.h"
#include "distribution109.h"
int main(void){int hi=0,lo=0,sh=0,sl=0;for(int seed=1;seed<=500;seed++){Game g,h;Pool102 p={0};for(int i=0;i<5;i++)p.id[20+i]=1;p.id[20]=5;p.style[10]=1;p.style[20]=5;start_custom(&g,7,1,5,4,2,seed);remap102(&g,&p);h=g;boarddist109(&g,&p,3,3,seed,2);boarddist109(&h,&p,3,3,seed,2);assert(!memcmp(&g,&h,sizeof g));int seen[99]={0};for(int i=0;i<49;i++){Cell c=g.c[0][i];assert(p.id[c.id]&&p.style[c.style]);seen[c.id]++;hi+=c.id==20;lo+=c.id==21;sh+=c.style==20;sl+=c.style==10;}for(int i=20;i<25;i++)assert(seen[i]);while(!g.done){int found=0;for(int i=0;i<49;i++)if(!g.c[0][i].found&&g.c[0][i].id==g.target){assert(pick(&g,i)==1);found++;}assert(found);}}assert(hi>3*lo&&sh>4*sl);printf("500 weighted deterministic puzzles completed; identity counts %d:%d, style counts %d:%d\n",hi,lo,sh,sl);}
