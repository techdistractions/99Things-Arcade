#include <assert.h>
#include "records138.h"
int main(void){Record138 a={0},b={0};a.result=1;b.result=-1;assert(better139(&a,&b,3));b.result=1;b.score=10;assert(better139(&b,&a,3));a.miss=1;assert(better139(&b,&a,0));a.miss=0;a.ms=20;b.ms=10;assert(better139(&b,&a,0));assert(!better139(&b,&b,3));puts("Ranking comparisons passed");}
