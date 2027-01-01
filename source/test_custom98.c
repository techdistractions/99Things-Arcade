#include <assert.h>
#include <stdio.h>
#include "custom98.h"
#include "records65.h"
int main(void){int n=0;for(int d=0;d<5;d++)for(int c=0;c<3;c++)for(int t=0;t<2;t++){assert(modified98(d,c,t)==(c!=preset_clear98(d)||t!=preset_timed98(d)));n++;}puts("30 classification cases passed");}
