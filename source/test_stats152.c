#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "stats133.h"
#include "ui131.h"
int main(void){Stats133 s={0};stats_help152(&s,900,1,0);stats_help152(&s,1000,1,1);stats_help152(&s,5000,0,1);stats_help152(&s,2000,1,1);assert(s.help_ms==3000);Stats133 old={7,8,9,0},v={0};memcpy(&v,&old,24);assert(v.ms==7&&v.found==8&&v.misses==9&&v.help_ms==0);assert(stats_size152(100,100,132)&&stats_size152(124,100,132)&&stats_size152(132,100,132)&&!stats_size152(125,100,132));for(int h=480;h<=2160;h+=120)for(int p=75;p<=200;p+=25){float u=fminf(h*16.f/9/400,fmaxf(.65f,h/720.f)*ui_auto131(h*16/9,h,p));float step=ui_stats_step152(h,u);assert(step>0&&70*u+6*step<=h);}puts("Help timing, legacy stats payload and six-row geometry passed");}
