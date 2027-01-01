#ifndef RULES72_INCLUDED
#define RULES72_INCLUDED
/* Classic found policy: 0 fade, 1 clear, 2 keep. */
static int insane72(int b,int c,int t){return b==4&&c==2&&t==1;}
static int valid72(int b,int d,int c,int t){return b>=1&&b<=4&&d>=0&&d<=4&&c>=0&&c<=2&&t>=0&&t<=1&&(d!=3||c==0)&&(d!=4||insane72(b,c,t));}
static void normalize72(int b,int *d,int *c,int t){if(*d==4&&!insane72(b,*c,t))*d=2;if(*d==3)*c=0;}
typedef struct {int saved,b,c,t;} Preset73;
static void difficulty73(Preset73 *p,int *b,int *d,int *c,int *t,int step){
 int next=(*d+step+5)%5;
 if(*d==4 && next!=4 && p->saved){*b=p->b;*c=p->c;*t=p->t;p->saved=0;}
 if(next==4){p->saved=1;p->b=*b;p->c=*c;p->t=*t;*b=4;*c=2;*t=1;}
 *d=next;if(next==3)*c=0;
}
#endif
