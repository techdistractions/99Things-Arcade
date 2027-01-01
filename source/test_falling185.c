#include <assert.h>
#include <stdio.h>
static int fallintersects185(float x,float y,float sz,int legacy){return sz>0&&x<(legacy?920:740)&&x+sz>(legacy?0:80)&&y<(legacy?560:610)&&y+sz>(legacy?80:20);}
static int fallhit185(float x,float y,float sz,int legacy,int px,int py){return fallintersects185(x,y,sz,legacy)&&px>=(legacy?0:80)&&px<(legacy?920:740)&&py>=(legacy?80:20)&&py<(legacy?560:610)&&px>=x&&px<x+sz&&py>=y&&py<y+sz;}
int main(void){
for(int legacy=0;legacy<2;legacy++){int bottom=legacy?560:610,top=legacy?80:20;for(int size=40;size<=80;size++){for(int y=bottom-size-1;y<=bottom+1;y++){assert(fallintersects185(100,y,size,legacy)==(y<bottom));assert(fallhit185(100,y,size,legacy,110,bottom-1)==(y<=bottom-1&&y+size>bottom-1));assert(!fallhit185(100,y,size,legacy,110,bottom));}assert(fallhit185(100,top-10,size,legacy,110,top));assert(!fallhit185(100,top-10,size,legacy,110,top-1));}}
assert(!fallhit185(100,590,0,0,110,600));assert(!fallhit185(70,590,40,0,79,600));assert(fallhit185(70,590,40,0,80,600));
/* Reverse draw order, skip collected objects, allow exposed portions. */
int found[2]={0,0};int picked=-1;for(int i=1;i>=0;i--)if(!found[i]&&fallhit185(100+i*30,580,50,0,140,600)){picked=i;break;}assert(picked==1);found[1]=1;picked=-1;for(int i=1;i>=0;i--)if(!found[i]&&fallhit185(100+i*30,580,50,0,140,600)){picked=i;break;}assert(picked==0);puts("P185 boundary and overlap assertions passed");}
