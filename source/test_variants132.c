#include <assert.h>
#include <stdio.h>
#include "variants132.h"
#include "collections128.h"
int main(void){Collection128 c={0};assert(variant132(0)==0);for(unsigned i=1;i<100000;i++){assert(variant132(i)>=1&&variant132(i)<=16);assert(variant132(i)==variant132(i+16));collection_add128(&c,i%99,0);}assert(c.unique==99&&c.total==99999);Collection128 restored=c;for(int i=0;i<99;i++)assert(variant132(c.count[i])==variant132(restored.count[i]));puts("P132 variant cycling and ledger restoration passed");}
