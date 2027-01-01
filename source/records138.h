#ifndef RECORDS138_H
#define RECORDS138_H
#include "custom136.h"
#include <errno.h>
typedef struct {char id[C136_LEN+1]; int result; unsigned score,ms,miss;} Record138;
static int write138(FILE*f,const Record138*r){return fprintf(f,"%s %d %u %u %u\n",r->id,r->result,r->score,r->ms,r->miss)>0;}
static int parse138(const char*s,Record138*r){unsigned char b[C136_N];char extra;Record138 v={0};if(sscanf(s,"%311s %d %u %u %u %c",v.id,&v.result,&v.score,&v.ms,&v.miss,&extra)!=5||!decode136(v.id,b)||!valid137(b)||(v.result!=1&&v.result!=-1))return 0;*r=v;return 1;}
static int better139(const Record138*a,const Record138*b,int profile){if(a->result!=b->result)return a->result>b->result;if(profile==3&&a->score!=b->score)return a->score>b->score;if(a->miss!=b->miss)return a->miss<b->miss;if(a->ms!=b->ms)return a->ms<b->ms;return a->score>b->score;}
#ifdef RECORD_COMMIT146
/* Single-process atomic append: failed commits leave the original intact. */
static int commit146(const char *path,const Record138 *r){
 char tmp[1100]; if(snprintf(tmp,sizeof tmp,"%s.tmp",path)>=(int)sizeof tmp)return 0;
 FILE *in=fopen(path,"rb"); if(!in&&errno!=ENOENT)return 0;
 FILE *out=fopen(tmp,"wb"); if(!out){if(in)fclose(in);return 0;}
 int ok=1,last='\n'; unsigned char buf[8192]; size_t n;
 if(in){while((n=fread(buf,1,sizeof buf,in))){last=buf[n-1];if(fwrite(buf,1,n,out)!=n){ok=0;break;}}if(ferror(in))ok=0;fclose(in);}
 if(ok&&last!='\n'&&fputc('\n',out)==EOF)ok=0;
 if(ok&&!write138(out,r))ok=0;
 if(fflush(out))ok=0;
 if(fclose(out))ok=0;
 if(ok)ok=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
 if(!ok)remove(tmp);return ok;
}
#endif
#endif
