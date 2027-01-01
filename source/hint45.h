#ifndef HINT45_H
#define HINT45_H
#include <math.h>
#include "scatter.h"
static int hint_nearest(const Scatter *g,float x,float y){int best=-1;float d=0;for(int i=0;i<g->n;i++)if(scatter_feedback(g,i)==SC_OK){float dx=g->a[i].x-x,dy=g->a[i].y-y,q=dx*dx+dy*dy;if(best<0||q<d){best=i;d=q;}}return best;}
static float hint_smooth(float t){t=fmaxf(0,fminf(1,t));return t*t*t*(10+t*(-15+6*t));}
static float hint_zoom(float current,float overview){return fmaxf(current,overview*1.5f);}
static int hint_style(int original,float t){
 static const int styles[]={11,10,7,12};
 if(t<0)return original;
 float phase=fmodf(t,4.7f);
 int i=(int)(phase/.8f);
 return phase<3.2f?styles[i]:original;
}
static float hint_motion(float t){return .5f+.5f*sinf(t*3.14159265f);}
#endif
