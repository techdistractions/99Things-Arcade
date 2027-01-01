#include "scatter.h"
#include <math.h>
#include <string.h>
static unsigned rnd(uint32_t *s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return *s;}
static int weighted111(uint32_t*r,const unsigned char*p,const int*ids,int n){unsigned sum=0;for(int i=0;i<n;i++)sum+=p[ids[i]]?p[ids[i]]:1;unsigned x=rnd(r)%sum;for(int i=0;i<n;i++){unsigned w=p[ids[i]]?p[ids[i]]:1;if(x<w)return ids[i];x-=w;}return ids[n-1];}
static float unit(uint32_t*s){return (rnd(s)&65535)/65536.f;}
/* Conservative rotated alpha bounds, including filter margin. */
static float bounds[99][4];
void scatter_bounds(int id,float l,float t,float r,float b){bounds[id][0]=l;bounds[id][1]=t;bounds[id][2]=r;bounds[id][3]=b;}
typedef struct {float x,y,c,s,hx,hy,ex,ey;} Box;
static Box box(Thing a){float *p=bounds[a.id],l=-.5f,t=-.5f,r=.5f,b=.5f;if(p[2]>p[0]&&p[3]>p[1]){l=p[0];t=p[1];r=p[2];b=p[3];}float c=cosf(a.angle*.01745329252f),s=sinf(a.angle*.01745329252f),dx=(l+r)*a.s*.5f,dy=(t+b)*a.s*.5f;Box q={a.x+dx*c-dy*s,a.y+dx*s+dy*c,c,s,(r-l)*a.s*.5f+2,(b-t)*a.s*.5f+2,0,0};q.ex=fabsf(c)*q.hx+fabsf(s)*q.hy;q.ey=fabsf(s)*q.hx+fabsf(c)*q.hy;return q;}
static int sep(Box a,Box b,float x,float y){return fabsf((a.x-b.x)*x+(a.y-b.y)*y)>=a.hx*fabsf(a.c*x+a.s*y)+a.hy*fabsf(-a.s*x+a.c*y)+b.hx*fabsf(b.c*x+b.s*y)+b.hy*fabsf(-b.s*x+b.c*y);}
static int fits(const Scatter*g,int i,Thing a,const Box *cache){Box q=box(a);if(q.x-q.ex<24||q.y-q.ey<24||q.x+q.ex>g->w-24||q.y+q.ey>g->h-24)return 0;for(int j=0;j<i;j++){Box b=cache[j];if(fabsf(q.x-b.x)>=q.ex+b.ex||fabsf(q.y-b.y)>=q.ey+b.ey)continue;if(!sep(q,b,q.c,q.s)&&!sep(q,b,-q.s,q.c)&&!sep(q,b,b.c,b.s)&&!sep(q,b,-b.s,b.c))return 0;}return 1;}
static void next(Scatter*g){g->target=-1;g->left=0;for(int i=0;i<99;i++)if(g->need[i]){g->target=i;g->left=g->need[i];break;}}
void scatter_pool103(Scatter*g,uint32_t seed,int clear,int level,int types,int rots,int styles,const unsigned char*ip,const unsigned char*rp,const unsigned char*sp){static const int ns[]={99,198,396,594,990},ts[]={10,25,50,75,99};static const float sizes[]={160,135,110,94,82};Box cache[SC_N];memset(g,0,sizeof *g);if(level<0||level>4)level=2;g->seed=seed;g->clear=clear;g->w=3840;g->h=2160;g->n=ns[level];g->types=types?types:ts[level];g->total=g->n;uint32_t r=seed?seed:1;int ids[99];for(int i=0;i<99;i++)ids[i]=i;for(int i=98;i>0;i--){int j=rnd(&r)%(i+1),t=ids[i];ids[i]=ids[j];ids[j]=t;}if(ip){int n=0;for(int i=0;i<99;i++)if(ip[i])ids[n++]=i;if(n)g->types=n;}int iw=0,sw=0;if(ip)for(int i=0;i<99;i++)iw|=ip[i]>1;if(sp)for(int i=0;i<21;i++)sw|=sp[i]>1;for(int i=0;i<g->n;i++)g->a[i].id=iw&&i>=g->types?weighted111(&r,ip,ids,g->types):ids[i%g->types];for(int i=g->n-1;i>0;i--){int j=rnd(&r)%(i+1),id=g->a[i].id;g->a[i].id=g->a[j].id;g->a[j].id=id;}uint32_t v=(seed^0x9e3779b9u)|1;for(int i=0;i<g->n;i++){Thing a=g->a[i];a.s=sizes[level]*(.78f+unit(&r)*.44f);a.angle=rots?90*(rnd(&v)%rots):unit(&r)*60-30;a.style=rnd(&v)%(styles?styles:1+2*level);if(rp){int k=(int)(a.angle/90);for(int j=0;j<4;j++)if(rp[j]&&k--==0){a.angle=90*j;break;}}if(sp){int k=a.style;for(int j=0;j<21;j++)if(sp[j]&&k--==0){a.style=j;break;}}if(sw){int si[21],sn=0;for(int j=0;j<21;j++)if(sp[j])si[sn++]=j;a.style=weighted111(&v,sp,si,sn);}int tries=0;do{a.x=unit(&r)*g->w;a.y=unit(&r)*g->h;if(++tries==400){a.s*=.91f;tries=0;}}while(!fits(g,i,a,cache));g->a[i]=a;cache[i]=box(a);g->need[a.id]++;}next(g);}
const char *category_names[SC_CATS]={"ANIMALS","CLOTHING","FOOD","TRANSPORT","NATURE","TECHNOLOGY","TOOLS","SPORTS","ACCESSORIES","OFFICE","HOUSEHOLD","TOYS & GAMES","MUSIC","NAUTICAL","ART & CRAFT","CELEBRATIONS"};
static const unsigned cats[99]={
8193u /* 0: OCTOPUS */,
8u /* 1: HELICOPTER */,
4u /* 2: PINEAPPLE */,
4096u /* 3: GUITAR */,
1u /* 4: BUTTERFLY */,
96u /* 5: MAGNET */,
8u /* 6: TRACTOR */,
16u /* 7: MUSHROOM */,
1u /* 8: PARROT */,
4096u /* 9: TRUMPET */,
8u /* 10: SCOOTER */,
32u /* 11: TELESCOPE */,
1u /* 12: DOG */,
1u /* 13: CAT */,
1u /* 14: RABBIT */,
1u /* 15: TURTLE */,
1u /* 16: SNAKE */,
1u /* 17: FROG */,
8193u /* 18: CRAB */,
1u /* 19: BEE */,
1u /* 20: LADYBUG */,
1u /* 21: ELEPHANT */,
8193u /* 22: WHALE */,
16u /* 23: CACTUS */,
16u /* 24: PALM TREE */,
16u /* 25: SUNFLOWER */,
4u /* 26: APPLE */,
4u /* 27: GRAPES */,
4u /* 28: WATERMELON */,
4u /* 29: CARROT */,
4u /* 30: BURGER */,
4u /* 31: PIZZA */,
4u /* 32: ICE CREAM */,
4u /* 33: DOUGHNUT */,
4u /* 34: CHEESE */,
4u /* 35: BREAD */,
4u /* 36: EGG */,
4u /* 37: TEA */,
4u /* 38: POPCORN */,
8u /* 39: ROCKET */,
8u /* 40: CAR */,
8u /* 41: BUS */,
8u /* 42: TRAIN */,
8200u /* 43: SAILBOAT */,
136u /* 44: BICYCLE */,
128u /* 45: BASKETBALL */,
128u /* 46: FOOTBALL */,
128u /* 47: TENNIS */,
128u /* 48: BOWLING */,
32896u /* 49: TROPHY */,
128u /* 50: DARTBOARD */,
2048u /* 51: DICE */,
2048u /* 52: GAMEPAD */,
64u /* 53: HAMMER */,
64u /* 54: WRENCH */,
16960u /* 55: SCISSORS */,
1280u /* 56: KEY */,
1024u /* 57: PADLOCK */,
1024u /* 58: LIGHT BULB */,
1088u /* 59: FLASHLIGHT */,
1024u /* 60: BROOM */,
1024u /* 61: SOAP */,
1024u /* 62: SPONGE */,
1024u /* 63: SHOWER */,
1024u /* 64: DOOR */,
1024u /* 65: HOUSE */,
32u /* 66: CAMERA */,
4128u /* 67: RADIO */,
1056u /* 68: TELEVISION */,
32u /* 69: LAPTOP */,
32u /* 70: PHONE */,
32u /* 71: BATTERY */,
4128u /* 72: HEADPHONES */,
4128u /* 73: MICROPHONE */,
32u /* 74: FLOPPY DISK */,
2u /* 75: T-SHIRT */,
2u /* 76: JEANS */,
2u /* 77: SNEAKER */,
258u /* 78: TOP HAT */,
256u /* 79: GLASSES */,
256u /* 80: HANDBAG */,
256u /* 81: RING */,
33024u /* 82: CROWN */,
512u /* 83: BOOKS */,
16896u /* 84: PENCIL */,
512u /* 85: PAPERCLIP */,
512u /* 86: PUSHPIN */,
512u /* 87: PACKAGE */,
512u /* 88: ENVELOPE */,
16384u /* 89: PALETTE */,
32768u /* 90: BALLOON */,
32768u /* 91: GIFT */,
1024u /* 92: BELL */,
1536u /* 93: HOURGLASS */,
8192u /* 94: COMPASS */,
8192u /* 95: ANCHOR */,
256u /* 96: SHIELD */,
256u /* 97: DIAMOND */,
2048u /* 98: TEDDY BEAR */};
int scatter_category(int id,int cat){return id>=0&&id<99&&cat>=0&&cat<SC_CATS&&((cats[id]>>cat)&1);}
static int matches(Hunt*h,int id){return h->left>0&&(h->kind==0?id==h->id:((cats[id]>>h->id)&1)&&(h->kind!=2||!h->seen[id]));}
void scatter_hunt(Scatter*g,int mode,int level){g->mode=mode;if(!mode)return;g->goals=mode==3?3:1;uint32_t r=(g->seed^0xabcdefu)|1;g->total=0;for(int k=0;k<g->goals;k++){Hunt*h=&g->hunt[k];h->kind=mode==3?k:mode;int counts[99]={0},choices[99],n=0;for(int i=0;i<g->n;i++){int id=g->a[i].id;if(h->kind==0)counts[id]++;else for(int c=0;c<SC_CATS;c++)if(cats[id]&(1<<c)){if(h->kind==1||!h->seen[id])counts[c]++;}h->seen[id]=1;}memset(h->seen,0,99);for(int i=0;i<(h->kind?SC_CATS:99);i++)if(counts[i] && (!h->kind || counts[i]>= (h->kind==2?2:5)))choices[n++]=i;if(!n)for(int i=0;i<(h->kind?SC_CATS:99);i++)if(counts[i])choices[n++]=i;h->id=choices[rnd(&r)%n];int want=h->kind==2?3+level:5+level*3;h->left=h->initial=counts[h->id]<want?counts[h->id]:want;g->total+=h->left;}g->target=-1;}
int scatter_eligible(const Scatter*g,int id){if(!g->mode)return id==g->target;for(int k=0;k<g->goals;k++){Hunt h=g->hunt[k];if(matches(&h,id))return 1;}return 0;}
int scatter_hit(const Scatter*g,float x,float y){for(int i=0;i<g->n;i++){const Thing*a=&g->a[i];if(a->found&&g->clear==0)continue;Box b=box(*a);float dx=x-b.x,dy=y-b.y;if(fabsf(dx*b.c+dy*b.s)<=b.hx&&fabsf(-dx*b.s+dy*b.c)<=b.hy)return i;}return -1;}
int scatter_feedback(const Scatter*g,int i){if(i<0||i>=g->n)return SC_EMPTY;const Thing*a=&g->a[i];if(a->found)return SC_DONE;if(scatter_eligible(g,a->id))return SC_OK;int done=0;for(int k=0;g->mode&&k<g->goals;k++){const Hunt*h=&g->hunt[k];if(h->kind?scatter_category(a->id,h->id):a->id==h->id){if(h->left&&h->kind==2&&h->seen[a->id])return SC_DUP; if(!h->left)done=1;}}return done?SC_DONE:SC_WRONG;}
int scatter_pick(Scatter*g,float x,float y,uint32_t now){int i=scatter_hit(g,x,y);if(scatter_feedback(g,i)!=SC_OK)return 0;Thing*a=&g->a[i];a->found=1;a->at=now;if(g->mode){for(int k=0;k<g->goals;k++){Hunt*h=&g->hunt[k];if(matches(h,a->id)){h->left--;h->seen[a->id]=1;g->total--;}}return 1;}g->total--;g->need[a->id]--;if(!--g->left)next(g);return 1;}
int scatter_valid(const Scatter*g){Box cache[SC_N];for(int i=0;i<g->n;i++){if(!fits(g,i,g->a[i],cache))return 0;cache[i]=box(g->a[i]);}return 1;}

/* Replace a collected slot without changing its footprint or overlapping neighbours. */
void scatter_replenish104(Scatter*g,int i,const unsigned char*pool){if(g->mode||i<0||i>=g->n||!g->a[i].found)return;Thing*a=&g->a[i];int old=a->id;Box cache[SC_N];for(int j=0;j<g->n;j++)cache[j]=box(g->a[j]);Thing candidate=*a;int order[99],n=0,weighted=0;if(pool)for(int j=0;j<99;j++){if(pool[j]&&j!=old&&j!=g->target)order[n++]=j;weighted|=pool[j]>1;}uint32_t rr=(g->seed^((unsigned)i*2654435761u)^a->at)|1;if(weighted)for(int j=0;j<n;j++){int id=weighted111(&rr,pool,order+j,n-j);int k=j;while(order[k]!=id)k++;order[k]=order[j];order[j]=id;}for(int k=1;k<=(weighted?n:98);k++){candidate.id=weighted?order[k-1]:(old+k*37)%99;if(candidate.id==g->target||(pool&&!pool[candidate.id]))continue;Box b=box(candidate);int ok=b.x-b.ex>=24&&b.y-b.ey>=24&&b.x+b.ex<=g->w-24&&b.y+b.ey<=g->h-24;for(int j=0;ok&&j<g->n;j++)if(j!=i){Box c=cache[j];if(!sep(b,c,b.c,b.s)&&!sep(b,c,-b.s,b.c)&&!sep(b,c,c.c,c.s)&&!sep(b,c,-c.s,c.c))ok=0;}if(ok){*a=candidate;break;}}a->found=0;a->at=0;g->need[a->id]++;g->total++;if(g->target<0)next(g);else if(g->target==a->id)g->left++;}

void scatter_start(Scatter*g,uint32_t seed,int clear,int level){scatter_custom(g,seed,clear,level,0,0,0);}

void scatter_custom(Scatter*g,uint32_t seed,int clear,int level,int types,int rots,int styles){scatter_pool103(g,seed,clear,level,types,rots,styles,0,0,0);}

void scatter_replenish(Scatter*g,int i){scatter_replenish104(g,i,0);}
