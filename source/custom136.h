#ifndef CUSTOM136_H
#define CUSTOM136_H
/* Versioned portable custom puzzle ID, byte encoding independent of struct padding. */
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#define C136_N 150
#define C136_LEN (3+2*C136_N+8)
static uint32_t hash136(const unsigned char *p){uint32_t h=2166136261u;for(int i=0;i<C136_N;i++)h=(h^p[i])*16777619u;return h;}
static int hex136(char c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;}
static void encode136(char *s,const unsigned char*p){strcpy(s,"C1-");for(int i=0;i<C136_N;i++)sprintf(s+3+i*2,"%02X",p[i]);sprintf(s+3+2*C136_N,"%08X",hash136(p));}
static void encode200(char*s,const unsigned char*p,int revised){encode136(s,p);if(revised&&p[0]==3){s[1]='2';sprintf(s+3+2*C136_N,"%08X",hash136(p)^0x200c200cu);}}
static int decode136(const char*s,unsigned char*p){unsigned char b[C136_N];uint32_t h=0;if(strlen(s)!=C136_LEN||(strncmp(s,"C1-",3)&&strncmp(s,"C2-",3)))return 0;for(int i=0;i<C136_N+4;i++){int a=hex136(s[3+i*2]),c=hex136(s[4+i*2]);if(a<0||c<0)return 0;if(i<C136_N)b[i]=a*16+c;else h=(h<<8)|(a*16+c);}if((s[1]=='2'&&b[0]!=3)||h!=(hash136(b)^(s[1]=='2'?0x200c200cu:0)))return 0;memcpy(p,b,sizeof b);return 1;}

/* Validate before mutating any live configuration. */
static int valid137(const unsigned char*b){int k=b[0];if(k>3||b[24]>3||b[25]>3)return 0;int cap=k==0||k==3?(b[5]+4)*(b[5]+4):99;if(b[5]>(k==2?4:3)||b[6]<(k==1||k==2?5:4)||b[6]>cap||b[7]<1||b[7]>4||b[8]<1||b[8]>21||b[9]>2||b[10]>1||b[11]>24||b[12]>10||b[13]>3||b[14]>1||b[15]>3||b[16]>1)return 0;if(b[17]<5||b[17]>15||b[18]<1||b[18]>4||b[19]<1||b[19]>21||b[20]+256*b[21]<50||b[20]+256*b[21]>400||b[22]>100||b[23]>1)return 0;int n=0;for(int i=26;i<150;i++){if(b[i]>(i>=146?1:5))return 0;if(i<125)n+=!!b[i];}return !n||(n>=(k==0?4:5)&&n<=(k==3?15:cap));}

#endif
