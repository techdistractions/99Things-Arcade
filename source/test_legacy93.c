#include "game.h"
#include "records65.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
void oldstart(Game*,int,int,int,uint32_t);
int main(){for(int d=0;d<5;d++)for(int s=1;s<=100;s++){Game a,b;oldstart(&a,11,4,d,s);start_version(&b,11,4,d,s,1);assert(!memcmp(a.c,b.c,sizeof a.c)&&a.target==b.target&&a.rng==b.rng);}for(int v=1;v<=2;v++){QID a={123,4,0,1,1,v},b;char id[32];qencode(id,a);assert(qdecode(id,&b)&&b.generation==v);a.size=1;nencode72(id,a);assert(ndecode72(id,&b)&&b.generation==v);}puts("500 legacy layouts and both ID versions passed");}
