/* Optional explicit identity/style/orientation pools. Zero count means automatic. */
typedef struct {unsigned char id[99],style[21],rot[4];} Pool102;
static int poolcount102(const unsigned char *p,int n){int c=0;for(int i=0;i<n;i++)c+=!!p[i];return c;}
static int poolitem102(const unsigned char*p,int n,int k){int c=poolcount102(p,n);if(!c)return k%n;k%=c;for(int i=0;i<n;i++)if(p[i]&&k--==0)return i;return 0;}
static void remap102(Game*g,const Pool102*p){int map[99];for(int i=0;i<99;i++)map[i]=i;for(int i=0;i<g->kinds;i++)if(poolcount102(p->id,99))map[g->order[i]]=poolitem102(p->id,99,i);for(int b=0;b<g->boards;b++)for(int i=0;i<g->w*g->h;i++){Cell*c=&g->c[b][i];c->id=map[c->id];c->rot=poolitem102(p->rot,4,c->rot);c->style=poolitem102(p->style,21,c->style);}for(int i=0;i<g->kinds;i++)g->order[i]=map[g->order[i]];g->target=map[g->target];}

/* Match manual pools always contain 5..15 identities. */
static void matchpool115(unsigned char *p){int n=poolcount102(p,99);for(int i=98;i>=0&&n>15;i--)if(p[i]){p[i]=0;n--;}for(int i=0;i<99&&n<5;i++)if(!p[i]){p[i]=1;n++;}}

static void matchresize116(unsigned char *p,int target){if(target<5)target=5;if(target>15)target=15;int n=poolcount102(p,99);for(int i=98;i>=0&&n>target;i--)if(p[i]){p[i]=0;n--;}for(int i=0;i<99&&n<target;i++)if(!p[i]){p[i]=1;n++;}}
static int matchtoggle116(unsigned char *p,int i){if(i<0||i>=99)return 0;int n=poolcount102(p,99);if(p[i]?n<=5:n>=15)return 0;p[i]=p[i]?0:1;return 1;}

/* Quantity changes retain surviving weights and explicit selections. */
static int variety120(unsigned char *p,int capacity,int automatic,int delta){int n=poolcount102(p,capacity),target=(n?n:automatic)+delta;if(target<1)target=1;if(target>capacity)target=capacity;if(n){for(int i=capacity-1;i>=0&&n>target;i--)if(p[i]){p[i]=0;n--;}for(int i=0;i<capacity&&n<target;i++)if(!p[i]){p[i]=1;n++;}}return target;}
