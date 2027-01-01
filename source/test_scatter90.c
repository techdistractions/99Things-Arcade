#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(void){Scatter g;scatter_start(&g,123,0,2);int changes=0;for(int k=0;k<2000;k++){int i;for(i=0;i<g.n;i++)if(!g.a[i].found&&g.a[i].id==g.target)break;assert(i<g.n);int old=g.a[i].id;assert(scatter_pick(&g,g.a[i].x,g.a[i].y,k+1));scatter_replenish(&g,i);changes+=old!=g.a[i].id;assert(g.total==g.n&&g.left>0);assert(scatter_valid(&g));int sum=0;for(int j=0;j<99;j++)sum+=g.need[j];assert(sum==g.n&&g.need[g.target]==g.left);}printf("2000 endless collections; %d changed identities\n",changes);}
