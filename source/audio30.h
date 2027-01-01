/* Original procedural miniature sound signatures, 48 kHz mono. */
#include <math.h>
#include <stdint.h>
#define AU_N 11520
#define AU_RATE 48000
/* One deliberately assigned gesture per identity, in canonical emoji order. */
static const unsigned char au_kind[99]={
  8,1,5,2,9,10,1,5,3,4,1,10,3,3,8,8,9,3,6,1,1,3,3,9,9,9,
  5,5,5,5,5,5,8,5,5,5,6,8,6,1,1,1,1,9,7,6,6,6,6,7,6,6,10,
  6,7,11,7,7,10,10,9,8,8,9,6,6,11,10,10,10,7,10,2,4,11,
  9,9,6,9,7,7,7,7,9,11,7,6,9,9,11,9,9,7,9,7,7,6,7,3};
static int au_old(int id,int style,int16_t *out){
 int k=id<99?au_kind[id]:12; int ms=k==11?75:k==7?140:k==1?120:105; int n=ms*48; float phase=0,lp=0,prev=0;uint32_t rng=12345u+id*7937u; float f=240+(id*37%13)*31;
 for(int i=0;i<n;i++){float t=(float)i/AU_RATE,u=(float)i/n,env=fminf(1,t/.003f)*powf(1-u,1.6f);rng=rng*1664525u+1013904223u;float noise=(float)(rng>>8)/8388608.f-1;lp+=.18f*(noise-lp);float hz=f,v=0;
 if(k==1)hz=90+id%7*19+120*u; if(k==3)hz=f*(1.1f+.35f*sinf(22*t)-.5f*u);if(k==12)hz=480-300*u;phase+=6.2831853f*hz/AU_RATE;float a=sinf(phase),b=sinf(phase*2.01f);
 switch(k){case 1:v=(.55f*lp+.35f*a+.1f*b)*(.35f+.65f*powf(sinf(6.2831853f*(id==1?36:23)*t),2));break;case 2:v=.65f*a+.22f*b+.13f*sinf(phase*3);env*=expf(-3*u);break;case 3:v=.65f*a+.25f*b+.1f*lp;break;case 4:v=.65f*a+.3f*sinf(phase*3);break;case 5:v=.65f*noise*expf(-7*u)+.35f*a;break;case 6:v=.5f*lp+.5f*a*expf(-6*u);break;case 7:v=.55f*sinf(phase*2)+.25f*sinf(phase*4.13f)+.2f*sinf(phase*6.7f);break;case 8:v=.65f*sinf(phase+3*sinf(phase*.5f))+.25f*lp;break;case 9:v=.75f*lp+.25f*a;break;case 10:v=.7f*a+.3f*(a>0?1:-1);v*=u<.45f?1:.45f;break;case 11:v=(.7f*noise+.3f*a)*(u<.25f||(u>.45f&&u<.7f)?1:.1f);break;default:v=.7f*a+.2f*b;}
 if(id==92)v=.65f*sinf(phase*2.8f)+.23f*sinf(phase*5.6f)+.12f*sinf(phase*7.9f);
 if(style==10||style==11||style==14||style==18)v=.85f*v+.15f*sinf(phase*(style==11?2:4.2f));else if(style==15||style==16||style==13||style==17||style==19)v=.55f*v+.45f*prev;else if(style==7||style==12||style==9)v*=.88f+.12f*sinf(phase*.31f);else if(style==20)v=.88f*v+.12f*a;prev=v;out[i]=(int16_t)(v*env*19000);}
 return n;
}
/* P031: physical gestures, not pitch variations of notification tones. */
static float hit(float t,float at,float decay){float x=t-at;return x<0?0:fminf(1,x/.0015f)*expf(-x/decay);}
static float osc(float f,float t){return sinf(6.2831853f*f*t);}
static float au_ring(float t,float at,float f,float d){float x=t-at;return hit(t,at,d)*(.7f*osc(f,x)+.22f*osc(f*2.76f,x)+.08f*osc(f*5.4f,x));}
static float voice(float phase,float f,float a,float b){float v=0;for(int h=1;h<=24;h++){float hz=f*h;float x=(hz-a)/180,y=(hz-b)/300;v+=sinf(phase*h)*(expf(-x*x)+.55f*expf(-y*y))/sqrtf(h);}return v;}
static int au_make(int id,int style,int16_t *out){
 switch(id){case 5:case 6:case 7:case 8:case 10:case 11:case 12:case 14:case 24:case 33:case 44:case 99:return au_old(id,style,out);}
 float buf[AU_N],low=0,slow=0,phase=0,peak=0,prev=0;uint32_t rng=918273+id*7919;int n=7200;
 for(int i=0;i<n;i++){float t=i/(float)AU_RATE,u=t/.15f; rng=rng*1664525u+1013904223u;float w=(rng>>8)/8388608.f-1;low+=.12f*(w-low);slow+=.015f*(w-slow);float h=w-low,wet=low-slow;float p=hit(t,0,.018f),q=hit(t,.065f,.022f),r=hit(t,.105f,.016f),v=0;float f=180+120*sinf(3.14159f*u);phase+=6.2831853f*f/AU_RATE;
 switch(id){
 case 0:v=wet*(p+q)*2+au_ring(t,.035f,230,.024f)*.3f;break; /* ink splash */
 case 1:v=(h*.6f+wet*2+osc(95,t)*.25f)*(p+hit(t,.045f,.012f)+hit(t,.09f,.012f));break;
 case 2:v=(h*.7f+wet*2)*(p+q*.7f+r*.3f);break;
 case 3:{float x=osc(196,t)+.5f*osc(392,t)+.25f*osc(588,t);float y=osc(294,t-.055f)+.5f*osc(588,t-.055f);v=tanhf(3*x)*hit(t,0,.04f)+tanhf(3*y)*hit(t,.055f,.035f);break;}
 case 4:v=wet*4*powf(sinf(6.283f*12*t),2);break;
 case 9:v=(osc(330,t)+.5f*osc(660,t)+.35f*osc(990,t)+.2f*osc(1320,t))*(hit(t,0,.035f)+hit(t,.075f,.035f));break;
 case 13:v=voice(phase, f,650-350*u,1800-700*u);break;
 case 15:v=au_ring(t,0,740,.035f)+au_ring(t,.075f,390,.045f);break;
 case 16:v=h*(hit(t,0,.035f)+hit(t,.075f,.035f));break;
 case 17:v=voice(phase, f,480,1100)*(.5f+.5f*sinf(6.283f*22*t))*(p+q)*2;break;
 case 18:v=h*(hit(t,.005f,.004f)+hit(t,.07f,.004f))+au_ring(t,.005f,1700,.006f)+au_ring(t,.07f,1300,.006f);break;
 case 19:v=tanhf(osc(190,t)*3)*(.25f+.75f*powf(sinf(6.283f*7*t),2));break;
 case 20:v=au_ring(t,0,310,.035f)+au_ring(t,.065f,490,.035f);break;
 case 21:v=(osc(65,t)+wet*2)*(p+q);break;
 case 22:v=voice(phase,f,350,750)*.7f;break;
 case 23:v=au_ring(t,0,220,.06f)+.3f*osc(440,t)*expf(-30*t);break;
 case 25:v=voice(phase,f,400,900);break;
 case 26:case 29:v=(h+wet)*(p+hit(t,.025f,.009f)+q*.6f+r*.3f)*(id==29?1.4f:1);break;
 case 27:case 28:v=wet*3*(p+q)+h*(id==28?.7f:.2f)*p;break;
 case 30:v=h*(.3f+.7f*fabsf(sinf(1300*t)*sinf(370*t)));break;
 case 31:v=voice(phase,f,500+300*u,1300)*(.5f+.5f*sinf(3.14159f*u));break;
 case 32:v=wet*3*(.3f+.7f*osc(25,t)*osc(25,t))+voice(phase,f,350,800)*.15f;break;
 case 34:v=h*p+wet*2*q;break;
 case 35:v=wet*p+au_ring(t,.035f,1700,.045f);break;
 case 36:v=h*p+wet*2*q;break;
 case 37:case 43:v=wet*3*(p+q)+h*.2f;break;
 case 38:v=(h+osc(180,t))*(hit(t,.008f,.006f)+hit(t,.075f,.007f));break;
 case 39:v=(h*.5f+wet*2+slow*3)*(.3f+.7f*u);break;
 case 40:v=(osc(440,t)+.3f*osc(880,t))*(hit(t,0,.025f)+hit(t,.075f,.025f));break;
 case 41:v=(osc(70,t)+osc(140,t)*.5f+wet)*(.6f+.4f*osc(24,t));break;
 case 42:v=(osc(370,t)+osc(466,t)*.5f+osc(740,t)*.3f)*(hit(t,0,.035f)+hit(t,.075f,.035f));break;
 case 45:v=(osc(95,t)+wet)*(p+q*.6f);break;
 case 46:v=(wet*2+osc(65,t))*p;break;
 case 47:v=(h*.5f+osc(280,t))*p;break;
 case 48:v=wet*2*(p+q+r);break;
 case 49:v=au_ring(t,0,660,.04f)+au_ring(t,.05f,990,.05f);break;
 case 50:v=h*p+osc(180,t)*q;break;
 case 51:v=h*(p+hit(t,.025f,.006f)+q+r);break;
 case 52:v=h*(hit(t,0,.004f)+hit(t,.065f,.004f));break;
 case 53:v=wet*p+au_ring(t,0,900,.02f);break;
 case 54:v=au_ring(t,0,1300,.025f)+au_ring(t,.06f,900,.02f);break;
 case 55:v=h*(hit(t,0,.008f)+hit(t,.07f,.008f));break;
 case 56:v=au_ring(t,0,1900,.03f)+au_ring(t,.025f,2400,.025f)+au_ring(t,.07f,1600,.025f);break;
 case 57:v=h*p+au_ring(t,.055f,600,.018f);break;
 case 58:v=au_ring(t,0,1400,.04f);break;
 case 59:v=h*p+au_ring(t,.02f,850,.02f);break;
 case 60:v=wet*3*(p+q);break;
 case 61:v=wet*2+au_ring(t,.055f,700,.018f);break;
 case 62:v=wet*3*(p+q);break;
 case 63:v=h*.6f+wet;break;
 case 64:v=wet*p+osc(90,t)*q;break;
 case 65:v=au_ring(t,0,520,.045f)+au_ring(t,.065f,390,.04f);break;
 case 66:v=h*(hit(t,0,.005f)+hit(t,.045f,.009f));break;
 case 67:v=h*.6f+osc(900,t)*.15f;break;
 case 68:v=wet+osc(60,t)*.4f;break;
 case 69:v=h*(p+q*.7f+r*.5f);break;
 case 70:v=au_ring(t,0,880,.025f)+au_ring(t,.065f,880,.025f);break;
 case 71:v=osc(180,t)*.5f+h*p;break;
 case 72:v=osc(90,t)*p+osc(180,t)*q;break;
 case 73:v=voice(phase,f,600,1400)*.6f;break;
 case 74:v=h*p+wet*q+au_ring(t,.09f,750,.01f);break;
 case 75:case 76:v=wet*2*(p+q)+h*.2f;break;
 case 77:v=wet*p+osc(110,t)*q;break;
 case 78:v=wet*2*p+au_ring(t,.05f,480,.03f);break;
 case 79:v=au_ring(t,0,2100,.025f)+h*q*.2f;break;
 case 80:v=wet*p+h*q;break;
 case 81:v=au_ring(t,0,2300,.045f);break;
 case 82:v=au_ring(t,0,880,.045f)+au_ring(t,.055f,1320,.04f);break;
 case 83:v=h*.6f*p+wet*q;break;
 case 84:v=h*(p+q+r)*.7f;break;
 case 85:v=au_ring(t,0,1600,.025f)+h*q;break;
 case 86:v=h*p+osc(450,t)*p;break;
 case 87:v=wet*p+h*q;break;
 case 88:v=h*(p+q)*.6f;break;
 case 89:v=wet*2*(p+q)+h*.15f;break;
 case 90:v=h*hit(t,.025f,.007f)+osc(140,t)*p;break;
 case 91:v=h*p+au_ring(t,.06f,1000,.035f);break;
 case 92:v=au_ring(t,0,1150,.065f);break;
 case 93:v=h*.6f+wet*.4f;break;
 case 94:v=au_ring(t,0,800,.025f)+au_ring(t,.06f,1200,.025f);break;
 case 95:v=wet*p+au_ring(t,.04f,380,.04f);break;
 case 96:v=au_ring(t,0,520,.045f)+h*p;break;
 case 97:v=au_ring(t,0,2200,.05f)+au_ring(t,.045f,3100,.035f);break;
 case 98:v=voice(phase,f,850,1900)*p*2;break;
 }
 /* Material filtering follows the gesture, never adds a separate pitched beep. */
 float delta=v-prev;prev=v;if(style==10||style==11||style==14||style==18)v+=delta*.22f;else if(style==15||style==16||style==13||style==17||style==19)v-=delta*.4f;else if(style==7||style==12||style==9)v*=.94f+.06f*osc(45,t);else if(style==20)v-=delta*.15f;
 v*=fminf(1,t/.002f)*fminf(1,(.15f-t)/.012f);buf[i]=v;if(fabsf(v)>peak)peak=fabsf(v);}
 for(int i=0;i<n;i++)out[i]=(int16_t)(buf[i]*17000/fmaxf(.01f,peak));return n;
}
#include "samples32.h"
static int au_sample(int id,int st,int variant,int16_t *out){
 const int16_t *p=0; int n=0;
 #define SAMPLE(i) case i:p=sample##i;n=sizeof(sample##i)/sizeof(int16_t);break
 switch(id){SAMPLE(1);SAMPLE(3);SAMPLE(9);SAMPLE(92);}
 #undef SAMPLE
 if(!p||variant==0)return au_make(id,st,out);
 float prev=0;for(int i=0;i<n;i++){float v=p[i],d=v-prev;prev=v;if(variant==2)v=18000*tanhf(v/9000.f);if(st==10||st==11||st==14||st==18)v+=d*.18f;else if(st==13||st==15||st==16||st==17||st==19)v-=d*.35f;v=fmaxf(-30000,fminf(30000,v));out[i]=(int16_t)v;}return n;
}
