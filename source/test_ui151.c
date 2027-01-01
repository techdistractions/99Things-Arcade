#include "ui131.h"
#include <assert.h>
#include <stdio.h>
int main(void){int dims[][2]={{640,480},{800,480},{960,544},{1280,720},{1280,800},{1920,1080},{2560,1440},{3840,2160}};int n=0;for(int i=0;i<8;i++)for(int p=75;p<=200;p+=25){int w=dims[i][0],h=dims[i][1],ow=w*p/100,oh=h*p/100;float x,y;ui_point151(w*.75f,h*.5f,w,h,ow,oh,1280,720,&x,&y);assert(fabsf(x-960)<.01f&&fabsf(y-360)<.01f);assert(fabsf(ui_axis151(w*.5f,w,ow)-ow*.5f)<.01f);n+=2;}printf("%d input mapping assertions passed\n",n);}
