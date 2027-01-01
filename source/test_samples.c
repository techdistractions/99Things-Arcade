#include <assert.h>
#include <stdio.h>
#include "audio30.h"
int main(){int16_t a[AU_N];for(int id=0;id<100;id++)for(int st=0;st<21;st++)for(int v=0;v<3;v++){int n=au_sample(id,st,v,a);assert(n>0&&n<=AU_N);long long e=0;for(int i=0;i<n;i++)e+=(long long)a[i]*a[i];assert(e>0);}puts("6300 variant checks passed");}
