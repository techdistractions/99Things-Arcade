#include "match.h"
#include "scatter.h"
#include <assert.h>
#include <stdio.h>
int main(void){unsigned char iw[15]={5,1,1,1,1},sw[21]={5,1};int a=0,b=0,c=0,d=0;for(int seed=1;seed<=100;seed++){Match m;match_custom94(&m,seed,0,5,1,2,100,0);match_weights111(&m,iw,sw);assert(match_legal(&m));assert(!match_scan(&m));for(int i=0;i<99;i++){a+=m.a[i]==0;b+=m.a[i]==1;c+=m.style[i]==0;d+=m.style[i]==1;}}assert(a>b*2&&c>d*3);printf("100 weighted Match boards: identities %d:%d, styles %d:%d\n",a,b,c,d);unsigned char ip[99]={5,1,1,1,1},rp[4]={1},sp[21]={5,1};a=b=c=d=0;for(int seed=1;seed<=20;seed++){Scatter g;scatter_pool103(&g,seed,0,0,5,1,2,ip,rp,sp);assert(scatter_valid(&g));for(int i=0;i<g.n;i++){assert(g.a[i].id<5);a+=g.a[i].id==0;b+=g.a[i].id==1;c+=g.a[i].style==0;d+=g.a[i].style==1;}}assert(a>b*2&&c>d*3);printf("20 weighted Scatter boards: identities %d:%d, styles %d:%d\n",a,b,c,d);}
