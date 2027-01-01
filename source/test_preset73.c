#include <assert.h>
#include <stdio.h>
#include "rules72.h"
int main(void){int count=0;for(int b=1;b<=4;b++)for(int d=0;d<4;d++)for(int c=0;c<3;c++)for(int t=0;t<2;t++)for(int step=-1;step<=1;step+=2){if(!valid72(b,d,c,t))continue;int B=b,D=d,C=c,T=t;Preset73 p={0};for(int j=0;j<5;j++){int oldB=B,oldC=C,oldT=T,oldD=D;difficulty73(&p,&B,&D,&C,&T,step);assert(valid72(B,D,C,T));if(D==4){assert(B==4&&C==2&&T==1);assert(p.b==oldB&&p.c==oldC&&p.t==oldT);}if(oldD==4)assert(!p.saved);count++;}assert(D==d);}Preset73 p={0};int b=2,d=0,c=1,t=0;difficulty73(&p,&b,&d,&c,&t,-1);difficulty73(&p,&b,&d,&c,&t,1);assert(b==2&&d==0&&c==1&&t==0);printf("%d preset transitions passed\n",count);}
