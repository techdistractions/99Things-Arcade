/* Session collection ledger, independent of recycled Scatter world slots. */
typedef struct {unsigned count[99],total; int style[99],order[99],unique;} Collection128;
static void collection_add128(Collection128 *c,int id,int style){if(id<0||id>=99)return;if(!c->count[id])c->order[c->unique++]=id;c->count[id]++;c->total++;c->style[id]=style;}
static int collection_limit128(int rows){return rows<1?99:(99+2)/3>rows?(99+2)/3-rows:0;}
