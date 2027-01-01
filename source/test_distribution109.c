#include <assert.h>
#include <stdio.h>
#include "game.h"
#include "select102.h"
#include "distribution109.h"
int main(void){for(int seed=1;seed<=300;seed++)for(int mode=0;mode<3;mode++){Game g;Pool102 p={0};for(int i=0;i<8;i++)p.id[i+20]=1;p.style[10]=p.style[20]=1;start_custom(&g,7,1,8,4,2,seed);remap102(&g,&p);boarddist109(&g,&p,mode,mode,seed,2);int n=0;while(!g.done){int found=0;for(int i=0;i<49;i++){Cell c=g.c[0][i];assert(p.id[c.id]&&p.style[c.style]);if(!c.found&&c.id==g.target){assert(pick(&g,i)==1);found++;n++;}}assert(found);}assert(n==49);}puts("900 distribution puzzles completed");}
