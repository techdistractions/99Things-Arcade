#ifndef STATS133_H
#define STATS133_H
#include <stdint.h>
#include <stddef.h>
typedef struct {uint64_t ms,found,misses,help_ms;} Stats133;
static void stats_step133(Stats133 *s,uint32_t delta,int active){if(active)s->ms+=delta;}
static void stats_help152(Stats133 *s,uint32_t delta,int active,int helping){if(active&&helping)s->help_ms+=delta;}
static int stats_size152(size_t size,size_t old,size_t full){return size==old||size==full||size==full-sizeof(uint64_t);}
#endif
