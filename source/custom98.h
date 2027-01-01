#ifndef CUSTOM98_H
#define CUSTOM98_H
static int preset_clear98(int d){return d==4?2:d<3;}
static int preset_timed98(int d){return d>0;}
static int modified98(int d,int c,int t){return c!=preset_clear98(d)||t!=preset_timed98(d);}
#endif
