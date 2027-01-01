#include "game.h"
#include <assert.h>
#include <stdio.h>
int main(void){for(int n=1;n<=4;n++){Game g;start(&g,11,n,1,123);int total=g.total,target=g.target;for(int b=0;b<n;b++){select_board(&g,b);g.cursor=b*11+3;}for(int b=0;b<n;b++){select_board(&g,b);assert(g.cursor==b*11+3);}select_board(&g,0);board(&g,-1);assert(g.board==n-1);board(&g,1);assert(g.board==0);select_board(&g,4);assert(g.board==0);assert(g.total==total&&g.target==target&&g.miss==0);}puts("Board selection, wrap, cursor restoration and state preservation passed");}
