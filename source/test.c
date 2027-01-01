#include "game.h"
#include <assert.h>
#include <stdio.h>
int main(void){Game g;int d,b,s,i,j,seed;for(seed=1;seed<=100;seed++)for(d=0;d<5;d++)for(s=4;s<=11;s++){if(s>7&&s!=11)continue;for(b=1;b<=(s==11?4:1);b++){start(&g,s,b,d,seed);move(&g,-1,-1);assert(g.cursor==g.w*g.h-1);while(!g.done){int old=g.total;for(j=0;j<b;j++){g.board=j;for(i=0;i<g.w*g.h;i++)if(!g.c[j][i].found&&g.c[j][i].id==g.target)assert(pick(&g,i)==1);}assert(g.total<old);}assert(!g.left);}}puts("4000 configurations completed");}
