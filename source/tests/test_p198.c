#include <assert.h>
static unsigned movescolor198(float p){return p<=.10f?0xf05252:p<=.30f?0xff983e:p<=.50f?0xf4d54e:0x61d895;}
static unsigned movemix198(unsigned a,unsigned b,float t){unsigned c=0;for(int k=0;k<24;k+=8){int x=(a>>k)&255,y=(b>>k)&255;c|=(unsigned)(x+(y-x)*t+.5f)<<k;}return c;}
int main(void){assert(movescolor198(1)==0x61d895);assert(movescolor198(.5001f)==0x61d895);assert(movescolor198(.5f)==0xf4d54e);assert(movescolor198(.3001f)==0xf4d54e);assert(movescolor198(.3f)==0xff983e);assert(movescolor198(.1001f)==0xff983e);assert(movescolor198(.1f)==0xf05252);assert(movescolor198(0)==0xf05252);assert(movemix198(0x61d895,0xf05252,0)==0x61d895);assert(movemix198(0x61d895,0xf05252,1)==0xf05252);return 0;}
