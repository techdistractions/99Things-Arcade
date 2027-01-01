/* Read-only presentation ordering: configuration first, then fastest time. */
static int roomcompare164b(const char *a,QScore x,const char *b,QScore y){
 int c=strncmp(a+3,b+3,4); if(c)return c;
 if(x.ms!=y.ms)return x.ms<y.ms?-1:1;
 if(x.miss!=y.miss)return x.miss<y.miss?-1:1;
 return strcmp(a,b);
}
