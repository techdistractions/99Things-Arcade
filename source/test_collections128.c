#include <assert.h>
#include <stdio.h>
#include "collections128.h"
int main(void){Collection128 c={0};for(int i=0;i<9900;i++)collection_add128(&c,i%99,i%21);assert(c.unique==99&&c.total==9900);for(int i=0;i<99;i++)assert(c.count[i]==100&&c.order[i]==i);collection_add128(&c,-1,0);collection_add128(&c,99,0);assert(c.total==9900);assert(collection_limit128(1)==32&&collection_limit128(33)==0);puts("Ledger: 9900 completions, 99 identities, invalid IDs and scroll bounds passed");}
