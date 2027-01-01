#include <assert.h>
#include <stdio.h>
#include "quality82.h"
int main(void){int a,b;int widths[]={1280,1920,2560,3840,7680},heights[]={720,1080,1440,2160,4320};for(int i=0;i<5;i++)for(int q=0;q<4;q++){qualitysize82(q,widths[i],heights[i],&a,&b);assert(a<=3840&&b<=2160);if(q==0)assert(a==854&&b==480);if(q==1)assert(a==1280&&b==720);if(q==3)assert(a==(i==4?3840:widths[i]));if(q==2)assert(a==(i<2?2560:i==4?3840:widths[i]));}puts("20 quality policy cases passed");}
