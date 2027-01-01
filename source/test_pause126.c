#include "pause126.h"
#include <assert.h>
#include <stdio.h>
int main(void){for(int c=0;c<2;c++)for(int i=0;i<4;i++){int want=i<(c?2:4)?i:-1;assert(pause_row126(640,348+i*58,c)==want);assert(pause_row126(450,324+i*58,c)==want);assert(pause_row126(829,371+i*58,c)==want);assert(pause_row126(640,372+i*58,c)==-1);assert(pause_row126(449,348+i*58,c)==-1);assert(pause_row126(830,348+i*58,c)==-1);}puts("48 pause hitbox assertions passed");}
