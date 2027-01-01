#include "match.h"
#include <string.h>
static unsigned rnd(Match*m,unsigned n){m->rng^=m->rng<<13;m->rng^=m->rng>>17;m->rng^=m->rng<<5;return m->rng%n;}
static unsigned vr(Match*m,unsigned n){m->visual^=m->visual<<13;m->visual^=m->visual>>17;m->visual^=m->visual<<5;return m->visual%n;}
static int pick111(Match*m,const unsigned char*w,int n,int visual){unsigned sum=0;for(int i=0;i<n;i++)sum+=w[i]?w[i]:1;unsigned x=visual?vr(m,sum):rnd(m,sum);for(int i=0;i<n;i++){unsigned a=w[i]?w[i]:1;if(x<a)return i;x-=a;}return n-1;}
static void appearance(Match*m,int i){m->rot[i]=vr(m,m->rotations);m->style[i]=m->sw111[0]?pick111(m,m->sw111,m->styles,1):vr(m,m->styles);}
static void swap(Match*m,int a,int b){int t=m->a[a];m->a[a]=m->a[b];m->a[b]=t;t=m->rot[a];m->rot[a]=m->rot[b];m->rot[b]=t;t=m->style[a];m->style[a]=m->style[b];m->style[b]=t;}
int match_scan(Match*m){int n=0;memset(m->mark,0,sizeof m->mark);for(int i=0;i<99;i++){int v=m->a[i];if(v<0)continue;if(i%11<9&&v==m->a[i+1]&&v==m->a[i+2])m->mark[i]=m->mark[i+1]=m->mark[i+2]=1;if(i<77&&v==m->a[i+11]&&v==m->a[i+22])m->mark[i]=m->mark[i+11]=m->mark[i+22]=1;}for(int i=0;i<99;i++)n+=m->mark[i];return n;}
int match_legal(Match*m){for(int i=0;i<99;i++)for(int d=0;d<2;d++){int j=i+(d?11:1);if(j>=99||(!d&&i%11==10)||m->a[i]==m->a[j])continue;swap(m,i,j);int n=match_scan(m);swap(m,i,j);if(n){match_scan(m);return 1;}}match_scan(m);return 0;}
static void fill(Match*m){do{for(int i=0;i<99;i++){int v;do{v=m->iw111[0]?pick111(m,m->iw111,m->kinds,0):rnd(m,m->kinds);}while((i%11>=2&&m->a[i-1]==v&&m->a[i-2]==v)||(i>=22&&m->a[i-11]==v&&m->a[i-22]==v));m->a[i]=v;appearance(m,i);}}while(!match_legal(m));}
void match_start(Match*m,int kinds,uint32_t seed){memset(m,0,sizeof *m);m->seed=seed;m->rng=seed?seed:1;m->visual=seed^0x9e3779b9u;if(!m->visual)m->visual=1;m->rotations=m->styles=1;m->kinds=kinds;m->challenge=-1;m->selected=-1;for(int i=0;i<kinds;i++){int v,ok;do{v=rnd(m,99);ok=1;for(int j=0;j<i;j++)if(m->ids[j]==v)ok=0;}while(!ok);m->ids[i]=v;}for(int i=0;i<3;i++){m->goal[i]=20;m->target[i]=i;}fill(m);}
void match_select(Match*m,int i,uint32_t now){if(m->done||m->phase||i<0||i>=99)return;int a=m->selected;m->cursor=i;if(a==i){m->selected=-1;return;}if(a<0||!((a/11==i/11&&(a-i==1||i-a==1))||a-i==11||i-a==11)){m->selected=i;m->selected_at=now;return;}swap(m,a,i);int valid=match_scan(m);swap(m,a,i);match_scan(m);m->selected=-1;m->from=a;m->to=i;m->phase=valid?3:4;m->until=now+180;if(valid){m->moves++;m->chain=1;m->turn_found=0;m->stats.turn_runs=0;}else m->invalid++;}
static int drop93(Match*m,int i){if(!m->weighted)return rnd(m,m->kinds);static const int weights[]={250,180,130,100,80},help[]={40,25,15,5,0};int w[15],sum=0;for(int v=0;v<m->kinds;v++){int k=match_goal_slot(m,v);w[v]=(k>=0&&(!m->endless||m->goal[k]>0))?(m->weighted==2?m->bias94:weights[m->difficulty]):100;w[v]*=m->iw111[v]?m->iw111[v]:1;sum+=w[v];}int n=rnd(m,sum),v=0;while(n>=w[v])n-=w[v++];if(m->chain<5&&rnd(m,100)<(m->weighted==2?m->help94:help[m->difficulty])){int x=i%11;int a=-1;if(i<77&&m->a[i+11]==m->a[i+22])a=m->a[i+11];if(x>=2&&m->a[i-1]==m->a[i-2])a=m->a[i-1];if(a>=0&&a<m->kinds)v=a;}return v;}
/* Count maximal straight runs once; intersecting runs share cleared cells. */
static void stats_clear155(Match*m){
 for(int i=0;i<99;i++)if(m->mark[i]){
  m->stats.cleared++;
  for(int d=0;d<2;d++){int step=d?11:1;int v=m->a[i],n=1;
   if((d?i>=11:i%11!=0)&&m->a[i-step]==v)continue;
   for(int j=i+step;j<99&&(d||j/11==i/11)&&m->a[j]==v;j+=step)n++;
   if(n>=3){m->stats.runs[n>=6?3:n-3]++;m->stats.turn_runs++;}
  }
 }
}
/* Each maximal run contributes once per direction. Physical marks stay unique. */
int match_credit199(const Match*m,int i){
 if(!m->mark[i])return 0;
 if(!m->scoring199)return 1;
 int v=m->a[i],n=0;
 for(int d=0;d<2;d++){int step=d?11:1,count=1;
  for(int j=i-step;j>=0&&(d||j/11==i/11)&&m->a[j]==v;j-=step)count++;
  for(int j=i+step;j<99&&(d||j/11==i/11)&&m->a[j]==v;j+=step)count++;
  n+=count>=3;
 }return n;
}
int match_shuffle195(Match*m,uint32_t now){if(!m->endless||m->done||m->phase)return 0;fill(m);m->selected=-1;m->phase=6;m->until=now+3000;return 1;}
void match_tick(Match*m,uint32_t now){if(!m->phase){if(!m->done&&m->challenge>0&&m->moves>=m->budget){m->done=(!m->goal[0]&&!m->goal[1]&&!m->goal[2])?1:-1;m->until=now;}return;}if((int32_t)(now-m->until)<0)return;if(m->phase==6){m->phase=0;return;}if(m->phase==3){swap(m,m->from,m->to);match_scan(m);m->phase=1;m->until=now+280;return;}if(m->phase==4){m->phase=5;m->until=now+200;return;}if(m->phase==5){m->phase=0;return;}if(m->phase==1){stats_clear155(m);int credit[99];for(int i=0;i<99;i++)credit[i]=match_credit199(m,i);for(int i=0;i<99;i++)if(m->mark[i]){int v=m->a[i];int k=match_goal_slot(m,v);if(k>=0&&m->goal[k]>0){m->goal[k]-=credit[i];if(m->goal[k]<0)m->goal[k]=0;m->turn_found=1;}m->score+=10*m->chain*credit[i];m->a[i]=-1;}for(int x=0;x<11;x++){int dst=8;for(int y=8;y>=0;y--)if(m->a[y*11+x]>=0){m->a[dst*11+x]=m->a[y*11+x];m->rot[dst*11+x]=m->rot[y*11+x];m->style[dst*11+x]=m->style[y*11+x];m->fall[dst*11+x]=dst-y;dst--;}int count=dst+1;while(dst>=0){m->a[dst*11+x]=drop93(m,dst*11+x);appearance(m,dst*11+x);m->fall[dst*11+x]=count;dst--;}}m->phase=2;m->until=now+300;}else{if(match_scan(m)){m->chain++;m->phase=1;m->until=now+280;}else{m->phase=0;if(m->chain>1)m->stats.cascade_turns++;if((unsigned)m->chain>m->stats.longest_chain)m->stats.longest_chain=m->chain;if(m->stats.turn_runs>1)m->stats.multi_run_turns++;m->stats.turn_runs=0;if(m->turn_found)m->collecting++;else m->setup++;if(m->endless){for(int k=0;k<3;k++)if(!m->goal[k]){int v;do{v=rnd(m,m->kinds);}while(v==m->target[0]||v==m->target[1]||v==m->target[2]);m->target[k]=v;m->initial[k]=m->goal[k]=12+rnd(m,9);m->completed++;}}int legal=match_legal(m);if(!legal){if(m->endless)match_shuffle195(m,now);else if(m->challenge<0)fill(m);}if(m->challenge>=0){if(!m->goal[0]&&!m->goal[1]&&!m->goal[2])m->done=1;else if(m->challenge&&m->moves>=m->budget)m->done=-1;else if(m->challenge&&!legal)m->done=-2;if(m->done)m->until=now;}}}}

/* Construct a witness path with deterministic greedy lookahead. Targets are
   derived from actual collected counts, so the witness proves feasibility. */
static void puzzle_version(Match*m,int difficulty,uint32_t seed,int challenge,int scoring){
 static const int kinds[]={5,7,8,9,10},rots[]={1,1,2,4,4},styles[]={1,2,4,7,9};
 match_start(m,kinds[difficulty],seed);m->weighted=1;m->difficulty=difficulty;m->rotations=rots[difficulty];m->styles=styles[difficulty];for(int i=0;i<99;i++)appearance(m,i);
 m->scoring199=scoring;Match sim=*m;for(int k=0;k<3;k++)sim.goal[k]=10000;uint32_t now=0;int turns=0;
 for(;turns<80;turns++){int best=-1,bi=-1,bj=-1;for(int i=0;i<99;i++)for(int d=0;d<2;d++){int j=i+(d?11:1);if(j>=99||(!d&&i%11==10)||sim.a[i]==sim.a[j])continue;swap(&sim,i,j);int n=match_scan(&sim),value=n;for(int k=0;k<99;k++)if(sim.mark[k]&&sim.a[k]<3)value+=(sim.goal[sim.a[k]]>9980?12:2)*match_credit199(&sim,k);swap(&sim,i,j);if(n&&value>best){best=value;bi=i;bj=j;}}if(bi<0)break;sim.selected=-1;match_select(&sim,bi,now);match_select(&sim,bj,now);while(sim.phase){now+=250;match_tick(&sim,now);}if(sim.goal[0]<=9980&&sim.goal[1]<=9980&&sim.goal[2]<=9980){turns++;break;}}
 for(int k=0;k<3;k++){int got=10000-sim.goal[k];m->initial[k]=m->goal[k]=got<20?got:20;}m->budget=turns+(turns*(5-difficulty)+4)/5;m->challenge=challenge;
}

void match_puzzle(Match*m,int d,uint32_t seed,int challenge){puzzle_version(m,d,seed,challenge,0);}
int match_goal_slot(const Match*m,int v){for(int k=0;k<3;k++)if(m->target[k]==v)return k;return -1;}
void match_endless(Match*m,int d,uint32_t seed){static const int kinds[]={5,7,8,9,10},rots[]={1,1,2,4,4},styles[]={1,2,4,7,9};match_start(m,kinds[d],seed);m->weighted=1;m->difficulty=d;m->endless=1;m->rotations=rots[d];m->styles=styles[d];for(int i=0;i<99;i++)appearance(m,i);for(int k=0;k<3;k++)m->initial[k]=m->goal[k]=12+rnd(m,9);}

void match_custom94(Match*m,uint32_t seed,int challenge,int kinds,int rotations,int styles,int bias,int help){match_start(m,kinds,seed);m->weighted=2;m->bias94=bias;m->help94=help;m->rotations=rotations;m->styles=styles;m->endless=!challenge;m->challenge=challenge?1:-1;m->budget=120;for(int i=0;i<99;i++)appearance(m,i);for(int k=0;k<3;k++)m->initial[k]=m->goal[k]=20;}

void match_weights111(Match*m,const unsigned char*i,const unsigned char*s){memcpy(m->iw111,i,m->kinds);memcpy(m->sw111,s,m->styles);fill(m);}

/* P191: versioned puzzle generation. Score legal moves without consuming RNG. */
static int options191(Match *m,int *objective){int n=0;*objective=0;for(int i=0;i<99;i++)for(int d=0;d<2;d++){int j=i+(d?11:1);if(j>=99||(!d&&i%11==10)||m->a[i]==m->a[j])continue;swap(m,i,j);if(match_scan(m)){n++;for(int k=0;k<99;k++)if(m->mark[k]&&m->a[k]<3){(*objective)++;break;}}swap(m,i,j);}match_scan(m);return n;}
static void puzzle_candidates(Match *m,int d,uint32_t seed,int challenge,int scoring){
 static const int spare[]={85,35,25,15,10};
 Match best;int bestscore=-1;
 for(unsigned attempt=0;attempt<4;attempt++){
  Match candidate;uint32_t s=seed+attempt*0x9e3779b9u;puzzle_version(&candidate,d,s,challenge,scoring);
  int obj,n=options191(&candidate,&obj),score=n+2*obj;
  if(candidate.goal[0]<20||candidate.goal[1]<20||candidate.goal[2]<20)score-=1000;
  if(attempt==0||score>bestscore){best=candidate;bestscore=score;}
  if(obj>=8&&n>=14&&score>=30)break;
 }
 *m=best;m->seed=seed;
 /* Recover exact witness length from the legacy budget formula. */
 int turns=1;while(turns<80&&turns+(turns*(5-d)+4)/5<m->budget)turns++;
 m->budget=turns+(turns*spare[d]+99)/100;
}

void match_puzzle191(Match*m,int d,uint32_t seed,int c){puzzle_candidates(m,d,seed,c,0);}
void match_puzzle199(Match*m,int d,uint32_t seed,int c){puzzle_candidates(m,d,seed,c,1);}
