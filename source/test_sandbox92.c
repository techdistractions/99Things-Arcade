#include "game.h"
#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(void){Game g;for(int s=4;s<=11;s+=(s==7?4:1)){for(int k=1;k<=s*s&&k<=99;k++){start_custom(&g,s,1,k,4,9,123);for(int i=0;i<g.w*g.h;i++){assert(g.c[0][i].id>=0&&g.c[0][i].id<99);assert(g.c[0][i].rot<4);assert(g.c[0][i].style<9);}while(!g.done){for(int i=0;i<g.w*g.h;i++)if(!g.c[0][i].found&&g.c[0][i].id==g.target)pick(&g,i);}}}Scatter r;scatter_custom(&r,123,0,2,17,2,3);assert(r.types==17&&scatter_valid(&r));for(int i=0;i<r.n;i++)assert(r.a[i].style<3);puts("Sandbox generation passed");}
