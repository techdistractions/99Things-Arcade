#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(){int freq[99]={0},same=0;Game a,b;unsigned seed=1234567;int prev[99]={0};for(int i=0;i<100000;i++){seed=seed*1664525u+1013904223u;start(&a,4,1,0,seed);start(&b,4,1,0,seed);assert(!memcmp(&a,&b,sizeof a));int seen[99]={0},overlap=0;for(int j=0;j<16;j++)seen[a.c[0][j].id]=1;for(int j=0;j<99;j++){freq[j]+=seen[j];overlap+=seen[j]*prev[j];prev[j]=seen[j];}same+=overlap==4;}int lo=100000,hi=0;for(int j=0;j<99;j++){if(freq[j]<lo)lo=freq[j];if(freq[j]>hi)hi=freq[j];assert(freq[j]>3500&&freq[j]<4600);}printf("100000 puzzles, all 99 identities, frequency %d..%d, identical consecutive sets %d\n",lo,hi,same);}
