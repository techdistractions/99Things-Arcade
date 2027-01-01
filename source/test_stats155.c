#include <assert.h>
#include <stdio.h>
#include "match.c"
int main(void){Match m;match_start(&m,7,42);for(int i=0;i<99;i++)m.a[i]=-1;for(int i=0;i<5;i++)m.a[i]=1;for(int i=1;i<4;i++)m.a[i*11+2]=1;assert(match_scan(&m)==8);assert(!m.stats.cleared);stats_clear155(&m);assert(m.stats.cleared==8&&m.stats.runs[2]==1&&m.stats.runs[1]==1&&m.stats.turn_runs==2);puts("Intersecting maximal runs and unique cleared cells passed");}
