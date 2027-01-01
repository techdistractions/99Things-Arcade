/* Board-only contrast transform, RGBA byte order. Scatter cache untouched. */
static inline unsigned board99_pixel(unsigned v,int st){
 unsigned a=v>>24; if(!a)return 0;
 unsigned r=v&255,g=(v>>8)&255,b=(v>>16)&255;
 if(st==5){r=125;g=150;b=156;} /* muted slate, distinct from ivory outline */
 else if(st==3||st==4||st==8||st==10||st==11||st==18){r=52+r*203/255;g=52+g*203/255;b=52+b*203/255;}
 return r|(g<<8)|(b<<16)|(a<<24);
}
