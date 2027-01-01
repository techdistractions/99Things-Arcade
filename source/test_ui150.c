#include "ui131.h"
#include <assert.h>
#include <stdio.h>
int main(void){int n=0;for(int h=480;h<=2160;h+=120)for(int p=75;p<=200;p+=25){float f=ui_auto131(h*16/9,h,p),k=ui_resume150(f);for(int i=0;i<3;i++){assert(ui_resume_hit150(900,260+i*82*k+32*k,f,3)==i);assert(ui_resume_hit150(900,260+i*82*k+73*k,f,3)==-1);n+=2;}assert(ui_resume_hit150(650,280,f,3)==-1);n++;}printf("%d resume geometry assertions passed\n",n);}
