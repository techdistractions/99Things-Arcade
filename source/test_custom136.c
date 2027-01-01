#include "custom136.h"
#include <assert.h>
int main(void){unsigned char a[C136_N],b[C136_N];char s[C136_LEN+1];for(unsigned j=0;j<10000;j++){for(int i=0;i<C136_N;i++)a[i]=(j*31+i*17)>>(i%7);encode136(s,a);assert(decode136(s,b)&&!memcmp(a,b,sizeof a));s[10]=s[10]=='0'?'1':'0';assert(!decode136(s,b));}puts("10000 round trips and 10000 corrupted IDs rejected");}
