#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
#include "match.h"
#define FALSE 0
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 2
static char* SDL_GetBasePath(void){return strdup("./");}
#define SDL_free free
static int CopyFileA(const char*a,const char*b,int unused){
    FILE*f=fopen(a,"rb"),*g=fopen(b,"wb");int ch;
    assert(f&&g);while((ch=fgetc(f))!=EOF)fputc(ch,g);fclose(f);return fclose(g)==0;
}
static int fail_life;
static int MoveFileExA(const char*a,const char*b,int flags){
    return !(fail_life&&strstr(b,"MATCHLIFE158.DAT"))&&rename(a,b)==0;
}
static int DeleteFileA(const char*a){return remove(a)==0;}
#include "save100.h"
#include "lifetime158.h"
static void reboot(void){
    free(life158_rows);life158_rows=NULL;life158_count=life158_cap=0;
    life158_loaded=life158_dirty=0;memset(&life158_before,0,sizeof life158_before);
}
static void start(Match*m,unsigned id){
    match_endless(m,1,42);m->life158.id[0]=0x80000001u;m->life158.id[1]=id;
    assert(life158_begin(m,NULL));
}
static void step(Match*m,unsigned variant){
    m->moves++;m->stats.runs[0]+=variant;m->stats.runs[1]++;
    m->stats.cleared+=3*variant+4;m->stats.multi_run_turns++;
    m->stats.cascade_turns++;m->chain=variant;
}
static void exact(unsigned runs,unsigned fours,unsigned cleared,unsigned turns,unsigned longest){
    uint64_t t[8];assert(life158_totals(t));assert(t[0]==runs&&t[1]==fours&&t[2]==0&&t[3]==0&&t[4]==cleared&&t[5]==turns&&t[6]==turns&&t[7]==longest);
}
static void old_endless(Match*m,size_t n){
    unsigned h[]={0x4d313030,n,checksum100(m,n)};FILE*f=fopen("ENDLESS100.DAT","wb");assert(f);
    assert(fwrite(h,sizeof h,1,f)==1&&fwrite(m,n,1,f)==1);assert(!fclose(f));
}
static void old_custom(Checkpoint141*c,size_t n){
    unsigned char raw[sizeof *c];memcpy(raw,&c->match,n);memcpy(raw+n,&c->elapsed,4);memcpy(raw+n+4,c->id,312);
    unsigned h[]={0x43313431,n+316,checksum100(raw,n+316)};FILE*f=fopen("CUSTOM141.DAT","wb");assert(f);
    assert(fwrite(h,sizeof h,1,f)==1&&fwrite(raw,h[1],1,f)==1);assert(!fclose(f));
}
int main(void){
    Match a,b,older;start(&a,1);older=a;save100(&a);
    step(&a,2);assert(life158_turn(&a));exact(2,1,10,1,2);save100(&a);
    assert(life158_turn(&a));save100(&a);exact(2,1,10,1,2);
    reboot();assert(load100(&b));assert(life158_begin(&b,NULL));assert(!memcmp(a.life158.id,b.life158.id,16));
    assert(life158_turn(&b));exact(2,1,10,1,2);
    /* Rollback and divergent replay: do not count move 1 twice; count
       ONLY the actual delta of move 2, not the replayed prefix. */
    b=older;assert(life158_begin(&b,NULL));step(&b,5);assert(life158_turn(&b));exact(2,1,10,1,2);
    step(&b,3);assert(life158_turn(&b));exact(5,2,23,2,3);save100(&b);
    /* New session with identical Game ID/seed: independently count. */
    start(&a,2);assert(a.seed==b.seed&&!life158_same(&a.life158,&b.life158));
    step(&a,1);assert(life158_turn(&a));exact(6,3,30,3,3);
    /* Atomic replacement failure leaves last valid ledger; a newer saved
       checkpoint repairs the unsaved snapshot after process restart. */
    fail_life=1;step(&a,4);assert(!life158_turn(&a)&&life158_dirty);
    save100(&a);reboot();exact(6,3,30,3,3);
    assert(load100(&b)&&b.life158.through==2);assert(life158_begin(&b,NULL));exact(10,4,46,4,4);
    assert(!life158_flush());fail_life=0;assert(life158_flush());reboot();exact(10,4,46,4,4);
    /* P157 payload retains stats and migration avoids retroactive import. */
    match_endless(&a,1,42);a.moves=7;a.stats.runs[0]=99;
    old_endless(&a,offsetof(Match,life158));assert(load100(&b)&&b.stats.runs[0]==99&&!life158_hasid(&b.life158));
    assert(life158_begin(&b,NULL));older=b;step(&b,2);assert(life158_turn(&b));exact(12,5,56,5,4);
    reboot();assert(life158_begin(&older,NULL));step(&older,6);assert(life158_turn(&older));exact(12,5,56,5,4);
    old_endless(&a,offsetof(Match,stats));assert(load100(&b)&&!b.stats.runs[0]);
    old_endless(&a,offsetof(Match,iw111));assert(load100(&b)&&!b.stats.runs[0]);
    /* Custom checkpoint P157 and P154 payloads, elapsed/ID and true backup
       fallback preserve the independent session snapshot. */
    Checkpoint141 c={0},d;unsigned char cfg[C136_N]={0};cfg[0]=3;cfg[1]=42;cfg[6]=6;cfg[7]=4;cfg[8]=4;cfg[17]=5;cfg[18]=2;cfg[19]=21;cfg[20]=180;cfg[22]=25;cfg[23]=1;
    encode136(c.id,cfg);match_custom94(&c.match,42,1,5,2,21,180,25);c.elapsed=654321;c.match.moves=7;c.match.stats.runs[0]=7;
    old_custom(&c,offsetof(Match,life158));assert(load141(&d)&&d.elapsed==c.elapsed&&!strcmp(c.id,d.id)&&d.match.stats.runs[0]==7);
    assert(life158_begin(&d.match,d.id));step(&d.match,2);assert(life158_turn(&d.match));assert(write141(&d));
    Checkpoint141 saved=d;step(&d.match,3);assert(life158_turn(&d.match));assert(write141(&d));
    FILE*f=fopen("CUSTOM141.DAT","wb");assert(f);fputs("bad",f);fclose(f);
    reboot();assert(load141(&d)&&!memcmp(&d,&saved,sizeof d));assert(life158_begin(&d.match,d.id));
    exact(17,7,79,7,4);step(&d.match,9);assert(life158_turn(&d.match));exact(17,7,79,7,4);
    old_custom(&c,offsetof(Match,stats));assert(load141(&d)&&d.elapsed==c.elapsed&&!strcmp(c.id,d.id)&&!d.match.stats.runs[0]);
    assert(clear141()&&!load141(&d));
    /* Drive the actual engine through valid and invalid swaps, with the
       same stable boundary used by the Windows render loop. */
    uint64_t base[8],after[8];assert(life158_totals(base));
    start(&a,3);unsigned now=0;
    for(int turns=0;turns<30;turns++){
        int old=a.moves;
        for(int i=0;i<99&&a.moves==old;i++)for(int k=0;k<2&&a.moves==old;k++){
            int j=i+(k?11:1);if(j>=99||(!k&&i%11==10))continue;
            a.selected=-1;match_select(&a,i,now);match_select(&a,j,now);
            while(a.phase){int prev=a.phase;now+=300;match_tick(&a,now);
                if(prev==2&&!a.phase)assert(life158_turn(&a));}
        }
        assert(a.moves==old+1);save100(&a);
    }
    assert(life158_totals(after));
    for(int i=0;i<4;i++)assert(after[i]-base[i]==a.stats.runs[i]);
    assert(after[4]-base[4]==a.stats.cleared&&after[5]-base[5]==a.stats.multi_run_turns&&after[6]-base[6]==a.stats.cascade_turns);
    assert(after[7]==(base[7]>a.stats.longest_chain?base[7]:a.stats.longest_chain));
    reboot();assert(load100(&b)&&life158_begin(&b,NULL));assert(life158_turn(&b));uint64_t final[8];assert(life158_totals(final)&&!memcmp(after,final,sizeof final));
    /* Temporary-file creation failure and unstable-turn rejection. */
    a=b;a.phase=1;assert(!life158_turn(&a));a.phase=0;
    assert(!mkdir("MATCHLIFE158.TMP",0700));step(&a,2);assert(!life158_turn(&a)&&life158_dirty);
    assert(!rmdir("MATCHLIFE158.TMP"));assert(life158_flush());assert(life158_totals(final));
    assert(final[0]==after[0]+2&&final[4]==after[4]+10);
    reboot();assert(life158_totals(after)&&!memcmp(final,after,sizeof final));
    /* Corrupt ledger must never be overwritten with empty totals. */
    reboot();f=fopen("MATCHLIFE158.DAT","wb");assert(f);fputs("bad",f);fclose(f);
    assert(!life158_load()&&!life158_flush());f=fopen("MATCHLIFE158.DAT","rb");char buf[4]={0};assert(fread(buf,1,3,f)==3&&!strcmp(buf,"bad"));fclose(f);
    puts("P158: lifetime replay, stable move deduplication, divergent rollback, independent sessions, failed replacement and checkpoint repair, legacy payloads, Custom backup/retirement, corruption protection passed.");
}
