/* Stable 16:9 scene sizes, independent of display scaling. Legacy quality IDs retained. */
static void qualitysize82(int q,int ow,int oh,int *a,int *b){
 int w=1280,h=720;
 if(q==5){w=640;h=360;}else if(q==0){w=854;h=480;}else if(q>=2){
 int units=ow/16; if(oh/9<units)units=oh/9; if(units>240)units=240;if(units<1)units=1;
 if(q==2&&units<160)units=160;
 w=units*16;h=units*9;
 }*a=w;*b=h;
}
