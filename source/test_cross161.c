#define main old_test_main
#include "test_life158.c"
#undef main
#include "cross160.h"
int main(void){MatchLife158 a={.id={0x43520003,123}},old;uint64_t t[4];assert(cross160_event(&a,1,0));old=a;assert(cross161_clock(&a,12000,3000));assert(cross161_clock(&a,12000,3000));assert(cross161_clock(&old,5000,1000));assert(cross161_totals(3,t)&&t[0]==1&&t[2]==12&&t[3]==3);fail_life=1;assert(!cross161_clock(&a,15000,4000));fail_life=0;assert(cross161_clock(&a,15000,4000));reboot();assert(cross161_totals(3,t)&&t[2]==15&&t[3]==4);puts("P161 clock rollback, repeated save, failed write retry and reload PASS");return 0;}
