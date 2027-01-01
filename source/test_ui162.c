#include <assert.h>
#include "ui131.h"
int main(void){for(int w=320;w<=3840;w+=80)for(int h=180;h<=2160;h+=60)for(int f=75;f<=200;f+=25){float u=ui_drawer_unit162(w,h,f/100.f),e=330*u;assert(u>0&&353*u<=w&&220*u<=h+.01f);assert(ui_drawer_tab162(e-55*u,20*u,e,u));assert(!ui_drawer_tab162(e-105*u,20*u,e,u));assert(!ui_drawer_tab162(e-55*u,40*u,e,u));assert(70*u+6*ui_stats_step152(h,u)<=h+.01f);}return 0;}
