#ifndef PAUSE126_H
#define PAUSE126_H
static int pause_row126(float x,float y,int confirm){if(x<450||x>=830||y<324||y>=324+(confirm?2:4)*58)return -1;int dy=(int)(y-324);return dy%58<48?dy/58:-1;}
#endif
