#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "select102.h"
int main(void){for(int start=5;start<=15;start++){unsigned char p[99]={0};matchresize116(p,start);assert(poolcount102(p,99)==start);for(int i=98;poolcount102(p,99)<15;i--)assert(matchtoggle116(p,i));assert(!matchtoggle116(p,50));for(int i=0;i<99&&poolcount102(p,99)>5;i++)if(p[i])assert(matchtoggle116(p,i));assert(poolcount102(p,99)==5);for(int i=0;i<99;i++)if(p[i])assert(!matchtoggle116(p,i));matchresize116(p,12);assert(poolcount102(p,99)==12);}puts("11 selection growth/shrink sequences passed");}
