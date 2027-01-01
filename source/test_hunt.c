#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(){for(int l=0;l<5;l++)for(int m=1;m<4;m++)for(int s=0;s<10;s++){Scatter g;scatter_start(&g,s,0,l);scatter_hunt(&g,m,l);while(g.total){int i;for(i=0;i<g.n;i++)if(!g.a[i].found&&scatter_eligible(&g,g.a[i].id))break;assert(i<g.n);assert(scatter_pick(&g,g.a[i].x,g.a[i].y,1));}for(int j=0;j<g.goals;j++)assert(!g.hunt[j].left);}puts("150 category/unique/mixed hunts completed");}
