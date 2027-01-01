#include "../custom136.h"
#include <assert.h>
int main(void){unsigned char p[C136_N]={3},q[C136_N];char s[C136_LEN+1];encode200(s,p,1);assert(s[1]=='2'&&decode136(s,q)&&!memcmp(p,q,sizeof p));s[1]='1';assert(!decode136(s,q));encode136(s,p);assert(decode136(s,q));s[1]='2';assert(!decode136(s,q));p[0]=2;encode200(s,p,1);assert(s[1]=='1'&&decode136(s,q));puts("Custom C1/C2 codec checks passed");}
