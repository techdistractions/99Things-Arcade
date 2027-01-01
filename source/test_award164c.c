#include <assert.h>
#include <stdlib.h>
static int pixels,hash;
static int hblend49(int a,int b,float f){int c=0;for(int k=0;k<24;k+=8)c|=(int)(((a>>k)&255)*(1-f)+((b>>k)&255)*f)<<k;return c;}
static void rect(int x,int y,int w,int h,int c){assert(x>=0&&y>=0&&x+w<=64&&y+h<=64&&w>0&&h>0);pixels++;hash=(hash*31u+c)&0x7fffffff;}
#include "award108.h"
int main(void){int seen[27],n=0;for(int k=0;k<3;k++)for(int t=0;t<3;t++)for(int l=0;l<3;l++){pixels=hash=0;awardart108(0,0,64,t,k,l,0);assert(pixels>100);if(!l){for(int i=0;i<n;i++)assert(seen[i]!=hash);seen[n++]=hash;}}assert(n==9);unsigned counts[3][3],medals[2]={7,12};awardcounts164(counts,511,1,medals);assert(counts[AWARD_STAR108][0]==9&&counts[AWARD_TROPHY108][1]==1&&counts[AWARD_MEDAL108][0]==7&&counts[AWARD_MEDAL108][1]==12&&counts[AWARD_MEDAL108][2]==0);awardcounts164(counts,0,0,medals);assert(counts[AWARD_STAR108][0]==0&&counts[AWARD_TROPHY108][1]==0);assert(awardclass108(9)==AWARD_MEDAL108&&awardclass108(0)==AWARD_STAR108&&awardclass108(8)==AWARD_TROPHY108);return 0;}
