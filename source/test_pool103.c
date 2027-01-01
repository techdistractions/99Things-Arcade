#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(void){unsigned char id[99]={0},rot[4]={0},style[21]={0};for(int i=0;i<10;i++)id[i*9]=1;rot[1]=rot[3]=1;style[10]=style[20]=1;for(int i=0;i<15;i++){Scatter g;scatter_pool103(&g,i+1,0,i%5,10,2,2,id,rot,style);assert(scatter_valid(&g));for(int j=0;j<g.n;j++){Thing a=g.a[j];assert(id[a.id]&&rot[(int)a.angle/90]&&style[a.style]);}}puts("15 explicit Scatter pools passed");}
