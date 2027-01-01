/* Portable Quick Things record format, generation 1. */
#include <stdio.h>
#ifndef RULES72_INCLUDED
#include "rules72.h"
#endif
#include <string.h>
typedef struct {unsigned seed; int size,diff,clear,timed,generation;} QID;
typedef struct {unsigned ms,miss; char initials[4];} QScore;
static int qvalid(QID q){return q.size>=4&&q.size<=7&&q.diff>=0&&q.diff<=3&&(q.clear==0||q.clear==1)&&(q.timed==0||q.timed==1);}
static void qencode(char *s,QID q){sprintf(s,"Q%d-%d%d%d%d-%08X",q.generation==2?2:1,q.size,q.diff,q.clear,q.timed,q.seed);}
static int qdecode(const char*s,QID*q){char tail;return sscanf(s,"Q%1d-%1d%1d%1d%1d-%8x%c",&q->generation,&q->size,&q->diff,&q->clear,&q->timed,&q->seed,&tail)==6&&(q->generation==1||q->generation==2)&&strlen(s)==16&&qvalid(*q);}
static unsigned qtrophy(unsigned mask,QID q,unsigned misses){if(misses||!qvalid(q)||!q.clear)return mask;if(qvalid(q)&&q.clear)mask|=1u<<(q.size-4+4*q.timed);if((mask&255)==255)mask|=256;return mask;}
static int qbetter(QScore a,QScore b,int timed){return timed?(a.ms<b.ms||(a.ms==b.ms&&a.miss<b.miss)):a.miss<b.miss;}
static int qinsert(QScore *a,int*n,QScore s,int timed){int i=0;while(i<*n&&!qbetter(s,a[i],timed))i++;if(i==3)return -1;if(*n<3)(*n)++;for(int j=*n-1;j>i;j--)a[j]=a[j-1];a[i]=s;return i;}

static void nencode72(char*s,QID q){sprintf(s,"N%d-%d%d%d%d-%08X",q.generation==2?2:1,q.size,q.diff,q.clear,q.timed,q.seed);}
static int ndecode72(const char*s,QID*q){char tail;return sscanf(s,"N%1d-%1d%1d%1d%1d-%8x%c",&q->generation,&q->size,&q->diff,&q->clear,&q->timed,&q->seed,&tail)==6&&(q->generation==1||q->generation==2)&&strlen(s)==16&&valid72(q->size,q->diff,q->clear,q->timed);}
