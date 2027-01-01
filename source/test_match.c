#include "match.h"
#include <assert.h>
#include <stdio.h>
int main(void){for(unsigned seed=1;seed<=200;seed++){Match m;match_start(&m,7,seed);assert(!match_scan(&m)&&match_legal(&m));unsigned now=0;for(int turn=0;turn<50;turn++){int old=m.moves;for(int i=0;i<99&&m.moves==old;i++)for(int d=0;d<2&&m.moves==old;d++){int j=i+(d?11:1);if(j>=99||(!d&&i%11==10))continue;m.selected=-1;match_select(&m,i,now);match_select(&m,j,now);if(m.moves==old)while(m.phase){now+=250;match_tick(&m,now);}}assert(m.moves==old+1);int steps=0;while(m.phase){now+=250;match_tick(&m,now);assert(++steps<1000);}assert(!match_scan(&m)&&match_legal(&m));for(int i=0;i<99;i++)assert(m.a[i]>=0&&m.a[i]<7);}}puts("10000 match turns passed");}
