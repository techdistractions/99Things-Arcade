#include "game.h"
#include <assert.h>
#include <stdio.h>
int main(void){for(int clear=0;clear<2;clear++)for(int s=4;s<=7;s++)for(int d=0;d<5;d++)for(int seed=1;seed<=100;seed++){Game g;start(&g,s,1,d,seed);g.clear=clear;int i=0;while(g.c[0][i].id!=g.target)i++;assert(pick(&g,i)==1);int total=g.total,left=g.left,target=g.target,miss=g.miss;Cell c=g.c[0][i];assert(pick(&g,i)==-1);assert(g.miss==miss+1&&g.total==total&&g.left==left&&g.target==target);assert(g.c[0][i].id==c.id&&g.c[0][i].style==c.style&&g.c[0][i].rot==c.rot&&g.c[0][i].found);assert(pick(&g,-1)==0&&g.miss==miss+1);}puts("4000 repeat-selection cases passed");}
