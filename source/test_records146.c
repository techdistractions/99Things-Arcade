#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 2
static int fail;
static int MoveFileExA(const char*a,const char*b,int flags){return !fail&&rename(a,b)==0;}
#define RECORD_COMMIT146
#include "records138.h"
int main(void){Record138 a={0},b;unsigned char id[C136_N]={0};id[6]=4;id[7]=1;id[8]=1;id[17]=5;id[18]=1;id[19]=1;id[20]=50;encode136(a.id,id);a.result=1;a.ms=123;remove("results146.txt");assert(commit146("results146.txt",&a));fail=1;assert(!commit146("results146.txt",&a));FILE*f=fopen("results146.txt","r");char line[512];assert(fgets(line,sizeof line,f)&&parse138(line,&b));assert(!fgets(line,sizeof line,f));fclose(f);fail=0;assert(commit146("results146.txt",&a));f=fopen("results146.txt","r");assert(fgets(line,sizeof line,f)&&parse138(line,&b));assert(fgets(line,sizeof line,f)&&parse138(line,&b));assert(!fgets(line,sizeof line,f));fclose(f);remove("results146.txt");puts("Atomic result commit, failed replacement, retry and identical distinct attempts passed");}
