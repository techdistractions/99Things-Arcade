/* P158 lifetime Match ledger. Include after save100.h (path/checksum helpers).
   Only actual gameplay invokes begin/turn; engine simulations never touch it.
   The first committed version of a stable move wins, even on a divergent
   recovery branch. Per-game statistics remain independent of this policy. */
#include <errno.h>
#include <stdlib.h>
#include <limits.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif
#define LIFE158_MAGIC 0x4c313538u
#define LIFE158_LIMIT 1000000u
static MatchLife158 *life158_rows;
static size_t life158_count,life158_cap;
static int life158_loaded,life158_dirty;
static MatchStats155 life158_before;
static int life158_hasid(const MatchLife158 *v){
    return v->id[0]||v->id[1]||v->id[2]||v->id[3];
}
static int life158_same(const MatchLife158 *a,const MatchLife158 *b){
    return !memcmp(a->id,b->id,sizeof a->id);
}
static size_t life158_find(const MatchLife158 *v){
    for(size_t i=0;i<life158_count;i++)
        if(life158_same(v,&life158_rows[i]))return i;
    return life158_count;
}
static int life158_reserve(size_t n){
    if(n<=life158_cap)return 1;
    if(n>LIFE158_LIMIT)return 0;
    size_t cap=life158_cap?life158_cap*2:16;
    if(cap<n)cap=n;
    if(cap>LIFE158_LIMIT)cap=LIFE158_LIMIT;
    void *p=realloc(life158_rows,cap*sizeof *life158_rows);
    if(!p)return 0;
    life158_rows=p;life158_cap=cap;return 1;
}
/* Fail closed on corrupt/unreadable files; never replace them with an
   empty ledger. Missing file is a legitimate first launch. */
static int life158_load(void){
    if(life158_loaded)return 1;
    char path[1024];path100(path,sizeof path,"MATCHLIFE158.DAT");
    FILE *f=fopen(path,"rb");
    if(!f){if(errno==ENOENT){life158_loaded=1;return 1;}return 0;}
    uint32_t h[3];MatchLife158 *rows=NULL;
    int ok=fread(h,sizeof h,1,f)==1&&h[0]==LIFE158_MAGIC&&h[1]<=LIFE158_LIMIT;
    if(ok&&h[1]){rows=malloc((size_t)h[1]*sizeof *rows);ok=rows&&fread(rows,sizeof *rows,h[1],f)==h[1];}
    if(ok)ok=h[2]==checksum100(rows,(size_t)h[1]*sizeof *rows)&&fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(ok)for(size_t i=0;i<h[1];i++)if(!life158_hasid(&rows[i])){ok=0;break;}
    if(!ok){free(rows);return 0;}
    free(life158_rows);life158_rows=rows;life158_count=life158_cap=h[1];life158_loaded=1;return 1;
}
static int life158_flush(void){
    if(!life158_load())return 0;
    if(!life158_dirty)return 1;
    char path[1024],tmp[1024];path100(path,sizeof path,"MATCHLIFE158.DAT");path100(tmp,sizeof tmp,"MATCHLIFE158.TMP");
    FILE *f=fopen(tmp,"wb");if(!f)return 0;
    uint32_t h[]={LIFE158_MAGIC,(uint32_t)life158_count,checksum100(life158_rows,life158_count*sizeof *life158_rows)};
    int ok=fwrite(h,sizeof h,1,f)==1&&fwrite(life158_rows,sizeof *life158_rows,life158_count,f)==life158_count;
    if(ok)ok=fflush(f)==0;
#ifdef _WIN32
    if(ok)ok=_commit(_fileno(f))==0;
#else
    if(ok)ok=fsync(fileno(f))==0;
#endif
    ok=fclose(f)==0&&ok;
    if(ok)ok=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
    DeleteFileA(tmp);if(ok)life158_dirty=0;return ok;
}
/* Return the canonical snapshot, preferring the ledger on equal moves.
   A newer checkpoint repairs a failed ledger write without double counting. */
static int life158_merge(MatchLife158 *v){
    if(!life158_hasid(v)||!life158_load())return 0;
    size_t i=life158_find(v);
    if(i==life158_count){
        if(!life158_reserve(i+1))return 0;
        life158_rows[life158_count++]=*v;life158_dirty=1;
    }else if(v->through>life158_rows[i].through){
        life158_rows[i]=*v;life158_dirty=1;
    }else *v=life158_rows[i];
    return 1;
}
/* Pre-P158 slots lack identities. Derive a stable migration key from the
   configuration, not the mutable board or elapsed time. New launches use
   OS-generated UUIDs instead and never share this reserved namespace. */
static void life158_legacy(Match *m,const char *custom){
    uint32_t a=2166136261u,b=0x9e3779b9u;
    if(custom){for(const unsigned char *p=(const unsigned char*)custom;*p;p++){a=(a^*p)*16777619u;b=(b+*p)*0x85ebca6bu;}}
    else {a=m->seed;b=(uint32_t)m->difficulty;}
    m->life158.id[0]=0x4c454741u;
    m->life158.id[1]=custom?1:0;m->life158.id[2]=a;m->life158.id[3]=b;
    /* No retroactive credit: old per-game counts are kept, but only future
       stable moves contribute to lifetime totals. */
    m->life158.through=(uint32_t)m->moves;
}
static int life158_begin(Match *m,const char *custom){
    if(m->moves<0||!life158_load())return 0;
    if(!life158_hasid(&m->life158)){
        life158_legacy(m,custom);
        size_t i=life158_find(&m->life158);
        if(i<life158_count){
            /* An old-format backup cannot erase a newer contribution. */
            uint32_t moves=m->life158.through;
            m->life158=life158_rows[i];
            if(moves>m->life158.through)m->life158.through=moves;
        }
    }
    life158_before=m->stats;
    return life158_merge(&m->life158);
}
static uint32_t life158_add(uint32_t a,uint32_t b){return UINT32_MAX-a<b?UINT32_MAX:a+b;}
static int life158_turn(Match *m){
    if(m->phase)return 0;
    MatchLife158 *v=&m->life158;
    if(!life158_hasid(v)||!life158_merge(v))return 0;
    if((uint32_t)m->moves>v->through){
        for(int i=0;i<4;i++)v->counts[i]=life158_add(v->counts[i],m->stats.runs[i]-life158_before.runs[i]);
        v->counts[4]=life158_add(v->counts[4],m->stats.cleared-life158_before.cleared);
        v->counts[5]=life158_add(v->counts[5],m->stats.multi_run_turns-life158_before.multi_run_turns);
        v->counts[6]=life158_add(v->counts[6],m->stats.cascade_turns-life158_before.cascade_turns);
        if((uint32_t)m->chain>v->counts[7])v->counts[7]=(uint32_t)m->chain;
        v->through=(uint32_t)m->moves;
        if(!life158_merge(v))return 0;
    }
    life158_before=m->stats;
    return life158_flush();
}
/* Shared foundation for future statistics/trophy presentation. */
static int life158_totals(uint64_t out[8]){
    memset(out,0,8*sizeof *out);if(!life158_load())return 0;
    for(size_t i=0;i<life158_count;i++){
        if(life158_rows[i].id[0]>=0x43520001u&&life158_rows[i].id[0]<=0x43520004u)continue;
        for(int j=0;j<7;j++)out[j]+=life158_rows[i].counts[j];
        if(out[7]<life158_rows[i].counts[7])out[7]=life158_rows[i].counts[7];
    }
    return 1;
}
