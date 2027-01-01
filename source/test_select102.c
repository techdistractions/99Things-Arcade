#include "game.h"
#include "select102.h"
#include <assert.h>
#include <stdio.h>
int main(void){Pool102 p={0};for(int i=0;i<8;i++)p.id[90+i]=1;p.style[10]=p.style[20]=1;p.rot[1]=p.rot[3]=1;for(int seed=1;seed<=1000;seed++){Game g;start_custom(&g,6,1,8,2,2,seed);remap102(&g,&p);while(!g.done){int n=0;for(int i=0;i<36;i++){Cell c=g.c[0][i];assert(p.id[c.id]&&p.style[c.style]&&p.rot[c.rot]);if(!c.found&&c.id==g.target){assert(pick(&g,i)==1);n++;}}assert(n);}}puts("1000 explicit pool puzzles completed");}
