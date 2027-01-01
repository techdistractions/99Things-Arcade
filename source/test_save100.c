#include "match.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void turn(Match*m,unsigned *now){int old=m->moves;for(int i=0;i<99&&m->moves==old;i++)for(int d=0;d<2&&m->moves==old;d++){int j=i+(d?11:1);if(j>=99||(!d&&i%11==10))continue;m->selected=-1;match_select(m,i,*now);match_select(m,j,*now);while(m->phase){*now+=300;match_tick(m,*now);}}assert(m->moves==old+1);}
int main(void){for(int d=0;d<4;d++)for(int seed=1;seed<=25;seed++){Match a,b;unsigned n=0;match_endless(&a,d,seed);for(int i=0;i<10;i++)turn(&a,&n);FILE*f=tmpfile();assert(f);assert(fwrite(&a,sizeof a,1,f)==1);rewind(f);assert(fread(&b,sizeof b,1,f)==1);fclose(f);unsigned q=n;for(int i=0;i<10;i++){turn(&a,&n);turn(&b,&q);assert(!memcmp(&a,&b,sizeof a));}}puts("100 checkpoint round trips; 1000 identical resumed turns");}
