#include "ui131.h"
#include <assert.h>
#include <stdio.h>
int main(void){int n=0;for(int k=50;k<=250;k++)for(int i=0;i<3;i++){float f=k/100.f;int y=ui_resume_y153(f,i),h=ui_resume_h153(f);assert(ui_resume_hit150(680,y,f,3)==i);assert(ui_resume_hit150(1219,y+h-1,f,3)==i);assert(ui_resume_hit150(680,y+h,f,3)==-1);assert(ui_resume_hit150(1220,y,f,3)==-1);n+=4;}printf("%d integer resume geometry assertions passed\n",n);}
