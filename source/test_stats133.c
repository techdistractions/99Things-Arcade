#include <assert.h>
#include "stats133.h"
int main(void){Stats133 s={0};stats_step133(&s,1000,1);stats_step133(&s,5000,0);assert(s.ms==1000);stats_step133(&s,UINT32_MAX,1);assert(s.ms==4294968295ULL);uint32_t a=UINT32_MAX-9,b=10;stats_step133(&s,b-a,1);assert(s.ms==4294968315ULL);return 0;}
