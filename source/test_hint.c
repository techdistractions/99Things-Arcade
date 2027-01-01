#include <assert.h>
#include <stdio.h>
#include "hint45.h"
int main(void){Scatter g;int n=0;for(int mode=0;mode<4;mode++)for(int level=0;level<5;level++)for(int seed=1;seed<=2;seed++){scatter_start(&g,seed,0,level);scatter_hunt(&g,mode,level);int i=hint_nearest(&g,g.w/2,g.h/2);assert(i>=0&&scatter_feedback(&g,i)==SC_OK);g.a[i].found=1;assert(hint_nearest(&g,g.w/2,g.h/2)!=i);n++;}assert(hint_smooth(0)==0&&hint_smooth(1)==1);assert(hint_zoom(.3f,.3f)>.449f&&hint_zoom(.3f,.3f)<.451f);assert(hint_zoom(.8f,.3f)==.8f);for(int j=0;j<21;j++){assert(hint_style(j,-1)==j);assert(hint_style(j,.1f)==11);assert(hint_style(j,.9f)==10);assert(hint_style(j,1.7f)==7);assert(hint_style(j,2.5f)==12);assert(hint_style(j,3.3f)==j);assert(hint_style(j,4.8f)==11);}printf("%d hint selection cases passed\n",n);}
