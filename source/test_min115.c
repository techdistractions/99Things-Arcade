#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "select102.h"
int main(void){unsigned char p[99];for(int n=0;n<=99;n++){memset(p,0,99);for(int i=0;i<n;i++)p[i]=3;matchpool115(p);assert(poolcount102(p,99)==(n<5?5:n>15?15:n));if(n)assert(p[0]==3);}puts("100 pool repair cases passed");}
