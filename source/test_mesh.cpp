#include <cmath>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include "mesh24.h"
int main(){static unsigned a[256*256];for(int y=0;y<256;y++)for(int x=0;x<256;x++){int d=(x-128)*(x-128)+(y-128)*(y-128);if(d<10000&&d>2500)a[y*256+x]=0xff3399ee;}for(int t=0;t<=180;t+=15){mesh24::render(a,256,t,30,24);int n=0;for(auto p:mesh24::out)n+=p!=0;assert(n>1000);assert(n<80000);if(t==0||t==180)assert(mesh24::out[160*320+160]==0);}puts("13 mesh angles passed; front/rear hole preserved");}
