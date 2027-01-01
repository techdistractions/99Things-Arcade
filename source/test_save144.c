#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "match.h"
#define FALSE 0
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 2
static char* SDL_GetBasePath(void){return strdup("./");}
#define SDL_free free
static int CopyFileA(const char*a,const char*b,int unused){FILE*f=fopen(a,"rb"),*g=fopen(b,"wb");int ch;assert(f&&g);while((ch=fgetc(f))!=EOF)fputc(ch,g);fclose(f);return fclose(g)==0;}
static int failmove,faildelete,move_count,fail_at;
static int MoveFileExA(const char*a,const char*b,int flags){return !failmove&&++move_count!=fail_at&&rename(a,b)==0;}
static int DeleteFileA(const char*a){return !faildelete&&remove(a)==0;}
#include "save100.h"
int main(void){
for(int k=0;k<2;k++)for(int stage=1;stage<=3;stage++){
Checkpoint141 c={0},d;unsigned char b[150]={0};b[0]=3;b[1]=42;b[6]=6;b[7]=4;b[8]=4;b[17]=5;b[18]=2;b[19]=21;b[20]=180;b[22]=25;b[23]=k;encode136(c.id,b);match_custom94(&c.match,42,k,5,2,21,180,25);c.elapsed=12345;c.match.moves=7;assert(clear141());assert(write141(&c));
int replacement=0;c.match.phase=1;assert(!exit144(&c,&replacement));assert(load141(&d)&&d.elapsed==12345&&d.match.moves==7);c.match.phase=0;c.elapsed=23456;failmove=1;assert(!exit144(&c,&replacement));failmove=0;assert(exit144(&c,&replacement));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));
replacement=1;c.elapsed=0;c.match.moves=0;move_count=0;fail_at=stage;assert(!exit144(&c,&replacement)&&replacement);fail_at=0;assert(exit144(&c,&replacement)&&!replacement);assert(load141(&d)&&!memcmp(&c,&d,sizeof c));FILE*f=fopen("CUSTOM141.DAT","wb");assert(f);fputs("bad",f);fclose(f);assert(load141(&d)&&!memcmp(&c,&d,sizeof c));
c.match.done=1;failmove=1;assert(!exit144(&c,&replacement));failmove=0;faildelete=1;assert(exit144(&c,&replacement));assert(!load141(&d));failmove=1;assert(exit144(&c,&replacement));failmove=faildelete=0;
}puts("6 exit-policy scenarios: unstable exit, write failure, replacement stage retry, exact resume, completion retirement and stale backup suppression passed");}
