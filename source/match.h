#include <stdint.h>
typedef struct {uint32_t runs[4],cleared,cascade_turns,longest_chain,multi_run_turns,turn_runs;} MatchStats155;
/* Independent play-session identity and monotonic lifetime contribution.
   The checkpoint stores this snapshot; the ledger keeps the highest committed
   stable move for each session, even if a gameplay backup rolls back. */
typedef struct {uint32_t id[4],through,counts[8];} MatchLife158;
typedef struct {int a[99],mark[99],fall[99],score,chain,moves,cursor,selected,phase,kinds,goal[3],ids[15];int rot[99],style[99],rotations,styles,done,budget,challenge,initial[3];int bias94,help94;int difficulty,weighted,from,to,endless,target[3],collecting,setup,invalid,completed,turn_found; uint32_t selected_at; uint32_t rng,visual,seed,until; unsigned char iw111[15],sw111[21]; MatchStats155 stats; MatchLife158 life158; uint32_t scoring199;} Match;
void match_weights111(Match*,const unsigned char*,const unsigned char*);
void match_start(Match*,int,uint32_t); int match_scan(Match*); int match_legal(Match*); void match_select(Match*,int,uint32_t); void match_tick(Match*,uint32_t);

void match_puzzle(Match*,int,uint32_t,int);

void match_endless(Match*,int,uint32_t);
int match_goal_slot(const Match*,int);

void match_custom94(Match*,uint32_t,int,int,int,int,int,int);
void match_puzzle191(Match*,int,uint32_t,int);

int match_shuffle195(Match*,uint32_t);

void match_puzzle199(Match*,int,uint32_t,int);
int match_credit199(const Match*,int);
