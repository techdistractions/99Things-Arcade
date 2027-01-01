/* Shared pixel-art award classes. Grade and visibility are presentation only. */
enum { AWARD_TROPHY108, AWARD_MEDAL108, AWARD_STAR108 };
static int awardmetal108(int tier){return tier==2?0xffd35b:tier==1?0xc8d9ef:0xd39b64;}
static int awardclass108(int id){return id==9||id==10?AWARD_MEDAL108:id==8||id==11?AWARD_TROPHY108:AWARD_STAR108;}
static int awardtier108(int id){return id==11?2:id==8||id==10?1:0;}
static int awardpixel108(int kind,int x,int y){
 int d=x-15;
 if(kind==AWARD_MEDAL108){if(y<11&& (abs(x-(7+y/2))<=2||abs(x-(23-y/2))<=2))return 4;int r=d*d+(y-20)*(y-20);if(r<=100)return r>=81?3:r>=49?2:1;}
 else if(kind==AWARD_STAR108){if(y<8&&(abs(x-(6+y))<=1||abs(x-(24-y))<=1))return 3;if(y>=7&&y<=10&&abs(d)<=2)return 2;/* five-point polygon */
 static const int px[]={15,19,29,22,25,15,5,8,1,11},py[]={10,17,18,23,31,27,31,23,18,17};int inside=0;for(int i=0,j=9;i<10;j=i++){if((py[i]>y)!=(py[j]>y)&&x<(px[j]-px[i])*(y-py[i])/(float)(py[j]-py[i])+px[i])inside=!inside;}if(inside)return x<15?2:1;}
 else {if(y>=3&&y<=17&&abs(d)<=10-(y-3)/2)return x<13?2:1;if(y>=5&&y<=14&&abs(d)>=10-(y-3)/2&&abs(d)<=14&&(y==5||y==14||abs(d)>=12))return 3;if(y>=17&&y<=24&&abs(d)<=2)return 2;if(y>=24&&y<=27&&abs(d)<=6)return 1;if(y>=28&&y<=30&&abs(d)<=10)return 3;}
 return 0;
}
static void awardart108(int x,int y,int s,int tier,int kind,int locked,float t){
 int c=awardmetal108(tier);(void)t;for(int j=0;j<32;j++)for(int k=0;k<32;k++){int v=awardpixel108(kind,k,j);if(!v)continue;int col=v==4?0x527da8:v==3?hblend49(c,0,.38f):v==2?hblend49(c,0xffffff,.36f):c;if(locked)col=hblend49(0x353b46,0x858b95,locked==2?.12f:.20f+v*.09f);int xx=x+k*s/32,yy=y+j*s/32;rect(xx,yy,(k+1)*s/32-k*s/32,(j+1)*s/32-j*s/32,col);}
}

/* Counts derive only from existing earned flags and persisted medal counters. */
static void awardcounts164(unsigned out[3][3],unsigned flags,int experiment,const unsigned medals[2]){
 for(int k=0;k<3;k++)for(int t=0;t<3;t++)out[k][t]=0;
 out[AWARD_MEDAL108][0]=medals[0];out[AWARD_MEDAL108][1]=medals[1];
 for(int i=0;i<9;i++)if(flags&(1u<<i))out[awardclass108(i)][awardtier108(i)]++;
 if(experiment)out[awardclass108(12)][awardtier108(12)]++;
}
