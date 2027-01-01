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
static int failmove,faildelete;
static int MoveFileExA(const char*a,const char*b,int flags){return !failmove&&rename(a,b)==0;}
static int DeleteFileA(const char*a){return !faildelete&&remove(a)==0;}
#include "save100.h"
int main(void){for(int k=0;k<2;k++){Checkpoint141 c={0},d;unsigned char b[150]={0};b[0]=3;b[1]=42;b[6]=6;b[7]=4;b[8]=4;b[17]=5;b[18]=2;b[19]=21;b[20]=180;b[22]=25;b[23]=k;encode136(c.id,b);match_custom94(&c.match,42,k,5,2,21,180,25);c.elapsed=12345;assert(write141(&c));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));c.elapsed++;assert(write141(&c));FILE*f=fopen("CUSTOM141.DAT","wb");fputs("bad",f);fclose(f);assert(load141(&d)&&d.elapsed==12345);c.match.phase=1;assert(!write141(&c));c.match.phase=0;failmove=1;assert(!write141(&c));assert(!clear141());failmove=0;assert(load141(&d));faildelete=1;assert(clear141());assert(!load141(&d));faildelete=0;c.elapsed=0;c.match.moves=0;assert(replace142(&c));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));f=fopen("CUSTOM141.DAT","wb");fputs("bad",f);fclose(f);assert(load141(&d)&&d.elapsed==0&&d.match.moves==0);assert(clear141());assert(!load141(&d));}Match a,b;match_endless(&a,1,42);save100(&a);assert(load100(&b));assert(a.seed==b.seed);puts("Custom puzzle/endless round trip, backup fallback, unstable rejection, clearing and legacy slot passed (POSIX file shim)");}
