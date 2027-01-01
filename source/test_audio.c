#include <assert.h>
#include <stdio.h>
#include "audio30.h"
int main(void){int16_t a[AU_N],b[AU_N];for(int id=0;id<100;id++)for(int st=0;st<21;st++){int n=au_make(id,st,a);assert(n>=60*48&&n<=AU_N);assert(a[0]==0);long long energy=0;for(int i=0;i<n;i++)energy+=(long long)a[i]*a[i];assert(energy>0);assert(au_make(id,st,b)==n);for(int i=0;i<n;i++)assert(a[i]==b[i]);}puts("2100 deterministic non-silent sound variants passed");}
