#include "scatter.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
int main(void){int ns[]={99,198,396,594,990},ts[]={10,25,50,75,99},tot[]={99,198,396,594,990};for(int l=0;l<5;l++)for(unsigned s=0;s<20;s++){Scatter a,b;scatter_start(&a,s,s%3,l);scatter_start(&b,s,s%3,l);assert(!memcmp(&a,&b,sizeof a));assert(scatter_valid(&a));for(int i=0;i<a.n;i++)assert(a.a[i].style>=0&&a.a[i].style<1+2*l);assert(a.n==ns[l]&&a.types==ts[l]&&a.total==tot[l]&&a.w==3840&&a.h==2160);int actual[99]={0};for(int i=0;i<a.n;i++)actual[a.a[i].id]++;for(int i=0;i<99;i++)assert(actual[i]==a.need[i]);int count=0;for(int i=0;i<99;i++)count+=a.need[i]>0;assert(count==ts[l]);for(int n=0;n<tot[l];n++){int i=0;while(i<a.n&&(a.a[i].found||a.a[i].id!=a.target))i++;assert(i<a.n);assert(scatter_pick(&a,a.a[i].x,a.a[i].y,n+1));assert(a.total==tot[l]-n-1);assert(!scatter_pick(&a,a.a[i].x,a.a[i].y,n+1));}assert(a.target==-1);}puts("100 rugs, 45540 collections passed");}
