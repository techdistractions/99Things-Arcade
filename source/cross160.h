/* Independent cross-mode ledger, using the Match ledger's atomic snapshot machinery. */
static MatchLife158 cross160_classic,cross160_scatter;
/* Reserved namespaces: Match UUIDs have high bit set; legacy Match uses LEGA. */
static int cross160_event(MatchLife158 *v,unsigned found,unsigned miss){
    if(!life158_hasid(v)||!life158_merge(v))return 0;
    v->through=life158_add(v->through,1);
    v->counts[0]=life158_add(v->counts[0],found);
    v->counts[1]=life158_add(v->counts[1],miss);
    return life158_merge(v)&&life158_flush();
}
static int cross160_kind(const MatchLife158 *v){return v->id[0]>=0x43520001u&&v->id[0]<=0x43520004u;}

/* Time counters use cumulative high-water marks, not replayed deltas.
   Store seconds in existing reserved fields; retain millisecond precision in saves. */
static int cross161_clock(MatchLife158 *v,uint64_t ms,uint64_t help){
    if(!life158_hasid(v)||!life158_merge(v))return 0;
    size_t i=life158_find(v);
    uint32_t a=ms/1000>UINT32_MAX?UINT32_MAX:(uint32_t)(ms/1000);
    uint32_t b=help/1000>UINT32_MAX?UINT32_MAX:(uint32_t)(help/1000);
    if(a>v->counts[2])v->counts[2]=a;
    if(b>v->counts[3])v->counts[3]=b;
    if(memcmp(v,&life158_rows[i],sizeof *v)){life158_rows[i]=*v;life158_dirty=1;}
    return life158_flush();
}
static int cross161_totals(unsigned kind,uint64_t out[4]){
    memset(out,0,4*sizeof *out);if(!life158_load())return 0;
    for(size_t i=0;i<life158_count;i++)if(life158_rows[i].id[0]==0x43520000u+kind)
        for(int j=0;j<4;j++)out[j]+=life158_rows[i].counts[j];
    return 1;
}
