#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "match.h"
#include <windows.h>
static char* SDL_GetBasePath(void){return NULL;}
#define SDL_free free
#include "save100.h"
int main(void){
char dir[MAX_PATH],tmp[MAX_PATH]; assert(GetTempPathA(MAX_PATH,tmp)); assert(GetTempFileNameA(tmp,"99T",0,dir)); assert(DeleteFileA(dir)); assert(CreateDirectoryA(dir,NULL)); assert(SetCurrentDirectoryA(dir));
for(int k=0;k<2;k++){Checkpoint141 c={0},d;unsigned char b[150]={0};b[0]=3;b[1]=42;b[6]=6;b[7]=4;b[8]=4;b[17]=5;b[18]=2;b[19]=21;b[20]=180;b[22]=25;b[23]=k;encode136(c.id,b);match_custom94(&c.match,42,k,5,2,21,180,25);c.elapsed=12345;c.match.moves=7;int replacement=1;assert(exit144(&c,&replacement));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));c.match.phase=1;assert(!exit144(&c,&replacement));c.match.phase=0;
HANDLE h=CreateFileA("CUSTOM141.DAT",GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);assert(h!=INVALID_HANDLE_VALUE);c.elapsed++;assert(!exit144(&c,&replacement));assert(CloseHandle(h));assert(exit144(&c,&replacement));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));replacement=1;c.elapsed=0;c.match.moves=0;assert(exit144(&c,&replacement));assert(DeleteFileA("CUSTOM141.DAT"));assert(load141(&d)&&!memcmp(&c,&d,sizeof c));c.match.done=1;replacement=1;assert(exit144(&c,&replacement)&&!replacement);assert(!load141(&d));}
DeleteFileA("CUSTOM141.DAT");DeleteFileA("CUSTOM141.BAK");assert(SetCurrentDirectoryA(tmp));assert(RemoveDirectoryA(dir));puts("Win32 checkpoint tests passed");return 0;}
