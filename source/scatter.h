#ifndef SCATTER_H
#define SCATTER_H
#include <stdint.h>
#define SC_N 990
#define SC_CATS 16
enum {SC_EMPTY,SC_OK,SC_WRONG,SC_DUP,SC_DONE};
typedef struct {float x,y,s,angle;int id,found,style;uint32_t at;} Thing;
typedef struct {int kind,id,left,initial; unsigned char seen[99];} Hunt;
typedef struct {Thing a[SC_N];float w,h;int target,left,total,clear,n,types,need[99];uint32_t seed; int mode, goals; Hunt hunt[3];} Scatter;
extern const char *category_names[SC_CATS];
int scatter_hit(const Scatter*,float,float);
int scatter_feedback(const Scatter*,int);
int scatter_category(int,int);
void scatter_hunt(Scatter*,int,int);
int scatter_eligible(const Scatter*,int);
void scatter_bounds(int,float,float,float,float);
void scatter_start(Scatter*,uint32_t,int,int);int scatter_pick(Scatter*,float,float,uint32_t);void scatter_replenish(Scatter*,int);int scatter_valid(const Scatter*);
#endif

void scatter_custom(Scatter*,uint32_t,int,int,int,int,int);

void scatter_pool103(Scatter*,uint32_t,int,int,int,int,int,const unsigned char*,const unsigned char*,const unsigned char*);

void scatter_replenish104(Scatter*,int,const unsigned char*);
