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
static int MoveFileExA(const char*a,const char*b,int flags){return rename(a,b)==0;}
static int DeleteFileA(const char*a){return remove(a)==0;}
#include "save100.h"
int main(void){for(int k=0;k<2;k++){Checkpoint141 c={0},d;unsigned char b[150]={0};b[0]=3;b[1]=42;b[6]=6;b[7]=4;b[8]=4;b[17]=5;b[18]=2;b[19]=21;b[20]=180;b[22]=25;b[23]=k;encode136(c.id,b);match_custom94(&c.match,42,k,5,2,21,180,25);c.elapsed=12345;{unsigned char raw[sizeof c];size_t old=offsetof(Match,stats);memcpy(raw,&c.match,old);memcpy(raw+old,&c.elapsed,4);memcpy(raw+old+4,c.id,312);unsigned h[]={0x43313431,old+316,checksum100(raw,old+316)};FILE*f=fopen("CUSTOM141.DAT","wb");assert(f);assert(fwrite(h,sizeof h,1,f)==1&&fwrite(raw,h[1],1,f)==1);fclose(f);assert(load141(&d)&&!memcmp(&c,&d,sizeof c));}c.match.stats.cleared=42;assert(write141(&c));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));c.elapsed++;assert(write141(&c));FILE*f=fopen("CUSTOM141.DAT","wb");fputs("bad",f);fclose(f);assert(load141(&d)&&d.elapsed==12345);c.match.phase=1;assert(!write141(&c));clear141();assert(!load141(&d));}Match a,b;match_endless(&a,1,42);{unsigned n=offsetof(Match,stats),h[]={0x4d313030,n,checksum100(&a,n)};FILE*f=fopen("ENDLESS100.DAT","wb");assert(f);assert(fwrite(h,sizeof h,1,f)==1&&fwrite(&a,n,1,f)==1);fclose(f);assert(load100(&b)&&!memcmp(&a,&b,sizeof a));}save100(&a);assert(load100(&b));assert(a.seed==b.seed);puts("Custom puzzle/endless round trip, backup fallback, unstable rejection, clearing and legacy slot passed (POSIX file shim)");}
