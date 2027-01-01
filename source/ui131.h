/* Shared bounded control geometry, independent of SDL. */
#ifndef UI131_H
#define UI131_H
#include <math.h>
static inline float ui_bound131(float f,float lo,float hi){return f<lo?lo:f>hi?hi:f;}
static inline float ui_auto131(int w,int h,int percent){float effective=fminf(h,w*720.f/1280);return (effective<=480?1.25f:effective<=720?1.10f:1.f)*percent/100.f;}
static inline int ui_row131(float x,float y,float left,float top,float width,float height,float pitch,int n){if(x<left||x>=left+width||y<top||y>=top+n*pitch)return -1;int i=(int)((y-top)/pitch);return y-top-i*pitch<height?i:-1;}
static inline float ui_resume150(float f){return ui_bound131(f,.75f,1.25f);}
static inline int ui_resume_y153(float f,int i){return (int)(260+i*82*ui_resume150(f));}
static inline int ui_resume_h153(float f){return (int)(64*ui_resume150(f));}
static inline int ui_resume_hit150(float x,float y,float f,int n){if(x<680||x>=1220)return -1;for(int i=0;i<n;i++){int top=ui_resume_y153(f,i);if(y>=top&&y<top+ui_resume_h153(f))return i;}return -1;}
static inline float ui_axis151(float x,int from,int to){return from>0&&to>0?x*to/from:x;}
static inline void ui_point151(float x,float y,int ww,int wh,int ow,int oh,int lw,int lh,float *a,float *b){*a=ui_axis151(ui_axis151(x,ww,ow),ow,lw);*b=ui_axis151(ui_axis151(y,wh,oh),oh,lh);}
static inline float ui_stats_step152(float h,float u){return fmaxf(0,fminf(86*u,(h-75*u)/6));}
static inline float ui_drawer_unit162(float w,float h,float factor){return fminf(fminf(w/400.f,h/220.f),fmaxf(.65f,h/720.f)*factor);}
static inline int ui_drawer_tab162(float x,float y,float edge,float u){return x>=edge-100*u&&x<edge-10*u&&y>=6*u&&y<33*u;}
#endif
