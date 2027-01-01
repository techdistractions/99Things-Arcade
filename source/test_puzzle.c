#include "match.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
int main(void){for(int d=0;d<5;d++)for(unsigned s=1;s<=40;s++){Match a,b;match_puzzle(&a,d,s,1);match_puzzle(&b,d,s,1);assert(!memcmp(&a,&b,sizeof a));assert(a.budget>0&&match_legal(&a)&&!match_scan(&a));for(int i=0;i<99;i++){assert(a.rot[i]<a.rotations&&a.style[i]<a.styles);}for(int k=0;k<3;k++)assert(a.goal[k]>0&&a.goal[k]<=20);}puts("200 deterministic puzzles passed");}
