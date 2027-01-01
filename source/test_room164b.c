#include <assert.h>
#include "records65.h"
#include "room164b.h"
int main(void){QScore a={100,0,"AAA"},b={200,0,"BBB"};assert(roomcompare164b("Q2-4001-00000001",b,"Q2-5001-00000001",a)<0);assert(roomcompare164b("Q2-4001-00000002",a,"Q2-4001-00000001",b)<0);assert(roomcompare164b("Q2-4001-00000001",a,"Q2-4001-00000002",a)<0);return 0;}
