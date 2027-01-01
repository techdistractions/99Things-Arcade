#include <stdint.h>
typedef struct {int id,rot,style,found;} Cell;
typedef struct {Cell c[4][99]; int w,h,boards,board,cursor,target,total,left,miss,clear,timed,done; int cursors[4]; uint32_t rng; int generation,kinds,order[99];} Game;
void start(Game*,int,int,int,uint32_t); int pick(Game*,int); void move(Game*,int,int); void board(Game*,int);

void select_board(Game*,int);

void start_custom(Game*,int,int,int,int,int,uint32_t);

void start_version(Game*,int,int,int,uint32_t,int);
