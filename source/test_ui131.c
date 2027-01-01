#include "ui131.h"
#include <assert.h>
#include <stdio.h>
int main(void){int dims[][2]={{854,480},{1280,720},{1920,1080},{2560,1440},{3840,2160},{1024,768},{720,1280}};int checks=0;for(int d=0;d<7;d++)for(int p=75;p<=200;p+=25){float f=ui_auto131(dims[d][0],dims[d][1],p);float r=ui_bound131(f,.75f,1.6f);for(int i=0;i<3;i++){assert(ui_row131(640,350-90*r+(i*90+36)*r,640-300*r,350-90*r,600*r,72*r,90*r,3)==i);checks++;}for(int i=0;i<4;i++){float k=ui_bound131(f,.75f,1.35f);float y=440+(348+i*58-440)*k;assert(y>270&&y<600);checks++;} }printf("%d geometry assertions passed\n",checks);}
