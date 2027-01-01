#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(void){unsigned char id[99]={0},rot[4]={0},style[21]={0};for(int i=0;i<10;i++)id[i*9]=1;rot[1]=rot[3]=1;style[10]=style[20]=1;Scatter g;scatter_pool103(&g,123,0,0,10,2,2,id,rot,style);for(int k=0;k<500;k++){int i=0;while(i<g.n&&g.a[i].id!=g.target)i++;assert(i<g.n);assert(scatter_pick(&g,g.a[i].x,g.a[i].y,k+1)!=SC_WRONG);scatter_replenish104(&g,i,id);assert(id[g.a[i].id]&&rot[(int)g.a[i].angle/90]&&style[g.a[i].style]);assert(scatter_valid(&g));}puts("500 restricted replenishments passed");}
