#include <assert.h>
#include <stdio.h>
#include "game.h"
#include "select102.h"
int main(void){int cases=0;for(int profile=0;profile<4;profile++)for(int cap=4;cap<=21;cap+=17)for(int start=1;start<=cap;start++){unsigned char p[21]={0};for(int i=0;i<start;i++)p[i]=3;int n=start;while(n<cap){n=variety120(p,cap,n,1);assert(poolcount102(p,cap)==n);assert(p[0]==3);}assert(variety120(p,cap,n,1)==cap);while(n>1){n=variety120(p,cap,n,-1);assert(poolcount102(p,cap)==n);}assert(variety120(p,cap,n,-1)==1&&p[0]==3);unsigned char a[21]={0};assert(variety120(a,cap,1,1)==2&&!poolcount102(a,cap));cases++;}printf("%d variety growth/shrink cases passed\n",cases);}
