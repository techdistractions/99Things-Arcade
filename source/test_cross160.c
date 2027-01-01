#define main old_test_main
#include "test_life158.c"
#undef main
#include "cross160.h"
int main(void){MatchLife158 a={.id={0x43520001,1}},b={.id={0x43520002,2}};assert(cross160_event(&a,1,0));assert(cross160_event(&a,0,1));assert(cross160_event(&b,1,0));reboot();assert(life158_load());assert(life158_count==2);assert(life158_rows[0].counts[0]==1&&life158_rows[0].counts[1]==1);uint64_t t[8];assert(life158_totals(t)&&t[0]==0&&t[1]==0);puts("cross-mode persistence and Match isolation PASS");return 0;}
