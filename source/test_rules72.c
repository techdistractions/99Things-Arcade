#include <assert.h>
#include "records65.h"
int main(void){int count=0;for(int b=1;b<=4;b++)for(int d=0;d<5;d++)for(int c=0;c<3;c++)for(int t=0;t<2;t++){QID q={0x12345678,b,d,c,t},z;char s[32];nencode72(s,q);int ok=valid72(b,d,c,t);assert(ndecode72(s,&z)==ok);if(ok){assert(z.seed==q.seed&&z.size==b&&z.diff==d&&z.clear==c&&z.timed==t);count++;}int dd=d,cc=c;normalize72(b,&dd,&cc,t);assert(valid72(b,dd,cc,t));}assert(count==81);puts("120 configurations checked; 81 valid N1 IDs round-tripped");}
