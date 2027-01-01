#include "game.h"
#include <string.h>
static unsigned raw(Game*g){g->rng^=g->rng<<13;g->rng^=g->rng>>17;g->rng^=g->rng<<5;return g->rng;}
static unsigned rnd(Game*g,unsigned n){unsigned v;if(g->generation==1)return raw(g)%n;unsigned limit=UINT32_MAX-UINT32_MAX%n;do{v=raw(g);}while(v>limit);return (v-1)%n;}
static void next(Game*g){int b,i;g->left=0;if(g->generation==2&&g->target>=0){for(int b=0;b<g->boards;b++)for(int i=0;i<g->w*g->h;i++)if(!g->c[b][i].found&&g->c[b][i].id==g->target)g->left++;if(g->left)return;}g->target=-1;if(g->generation==2){for(int k=0;k<g->kinds;k++){int id=g->order[k];for(int b=0;b<g->boards;b++)for(int i=0;i<g->w*g->h;i++)if(!g->c[b][i].found&&g->c[b][i].id==id)g->left++;if(g->left){g->target=id;break;}}g->done=!g->total;return;}for(b=0;b<g->boards;b++)for(i=0;i<g->w*g->h;i++)if(!g->c[b][i].found&&(g->target<0||g->c[b][i].id<g->target))g->target=g->c[b][i].id;for(b=0;b<g->boards;b++)for(i=0;i<g->w*g->h;i++)if(!g->c[b][i].found&&g->c[b][i].id==g->target)g->left++;g->done=!g->total;}
void start_custom_version(Game*g,int size,int boards,int kinds,int rots,int styles,uint32_t seed,int version){int b,i,j,n;Cell t;memset(g,0,sizeof *g);g->rng=seed?seed:1;g->generation=version;g->target=-1;g->w=size;g->h=size==11?9:size;g->boards=boards;g->clear=1;g->timed=1;n=g->w*g->h;g->total=n*boards;if(kinds<1)kinds=1;if(kinds>n)kinds=n;g->kinds=kinds;for(i=0;i<99;i++)g->order[i]=i;if(version==2)for(i=0;i<kinds;i++){j=i+rnd(g,99-i);int v=g->order[i];g->order[i]=g->order[j];g->order[j]=v;}for(b=0;b<boards;b++){for(i=0;i<n;i++){g->c[b][i]=(Cell){g->order[i%kinds],rnd(g,rots),rnd(g,styles),0};}for(i=n-1;i>0;i--){j=rnd(g,i+1);t=g->c[b][i];g->c[b][i]=g->c[b][j];g->c[b][j]=t;}}next(g);}
int pick(Game*g,int i){Cell*c;if(g->done||i<0||i>=g->w*g->h)return 0;c=&g->c[g->board][i];if(c->found){g->miss++;return -1;}if(c->id!=g->target){g->miss++;return -1;}c->found=1;g->total--;next(g);return 1;}
void move(Game*g,int x,int y){g->cursor=((g->cursor/g->w+y+g->h)%g->h)*g->w+(g->cursor%g->w+x+g->w)%g->w;}
void select_board(Game*g,int b){if(b<0||b>=g->boards||b==g->board)return;g->cursors[g->board]=g->cursor;g->board=b;g->cursor=g->cursors[b];}
void board(Game*g,int d){select_board(g,(g->board+d+g->boards)%g->boards);}

void start_version(Game*g,int size,int boards,int d,uint32_t seed,int version){static int kinds[]={15,30,45,65,90},rots[]={1,2,3,4,4},styles[]={2,4,6,7,9};start_custom_version(g,size,boards,size==11?kinds[d]:size,rots[d],styles[d],seed,version);g->clear=d<3;g->timed=d>0;}

void start_custom(Game*g,int s,int b,int k,int r,int t,uint32_t seed){start_custom_version(g,s,b,k,r,t,seed,2);}
void start(Game*g,int s,int b,int d,uint32_t seed){start_version(g,s,b,d,seed,2);}
