#include <assert.h>
#include <stdio.h>
#include "board99.h"
int main(void){unsigned n=0;for(int a=0;a<256;a++)for(int l=0;l<256;l++){unsigned v=(unsigned)a<<24|l*0x10101u;for(int st=0;st<20;st++){unsigned q=board99_pixel(v,st);assert(q>>24==(unsigned)a);if(a&&st==5)assert((q&0xffffff)==0x9c967d);if(a&&st==3)assert((q&255)>=52);if(a&&st==0)assert(q==v);n++;}}printf("%u pixel checks passed\n",n);}
