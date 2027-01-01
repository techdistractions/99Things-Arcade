#include "custom136.h"
#include <assert.h>
int main(void){unsigned char b[150]={0};b[6]=6;b[7]=4;b[8]=4;b[17]=5;b[18]=2;b[19]=4;b[20]=180;for(int k=0;k<4;k++){b[0]=k;assert(valid137(b));}b[0]=0;b[6]=17;assert(!valid137(b));b[6]=6;b[26]=1;assert(!valid137(b));for(int i=26;i<30;i++)b[i]=1;assert(valid137(b));b[146]=2;assert(!valid137(b));b[146]=1;assert(valid137(b));puts("semantic validation cases passed");}
