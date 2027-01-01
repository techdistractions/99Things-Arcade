/* Anti-aliased arc mesh: transparent one-physical-pixel fringe, rounded caps. */
static void arc149(float x,float y,float rad,float thick,float start,float span,unsigned col){
 if(rad<=0||thick<=0||span<=0)return;
 float sx,sy;SDL_RenderGetScale(r,&sx,&sy);float aa=1.f/fmaxf(.1f,fminf(sx,sy));
 float half=fminf(thick*.5f,rad),mid=rad-half; int n=(int)ceilf(span*fmaxf(12,mid/3));if(n<2)n=2;if(n>512)n=512;
 SDL_Vertex v[2052];int idx[9216],ni=0;SDL_Color c={col>>16,col>>8,col,255},fade=c;fade.a=0;
 float rr[4]={fmaxf(0,mid-half-aa*.5f),fmaxf(0,mid-half+aa*.5f),mid+half-aa*.5f,mid+half+aa*.5f};if(rr[2]<rr[1])rr[2]=rr[1];
 for(int i=0;i<=n;i++){float a=start+span*i/n;for(int j=0;j<4;j++)v[i*4+j]=(SDL_Vertex){{x+cosf(a)*rr[j],y+sinf(a)*rr[j]},j==0||j==3?fade:c,{0,0}};if(i<n)for(int j=0;j<3;j++){int k=i*4+j;idx[ni++]=k;idx[ni++]=k+4;idx[ni++]=k+1;idx[ni++]=k+1;idx[ni++]=k+4;idx[ni++]=k+5;}}
 SDL_BlendMode old;SDL_GetRenderDrawBlendMode(r,&old);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_RenderGeometry(r,NULL,v,(n+1)*4,idx,ni);
 if(span<6.28318f)for(int end=0;end<2;end++){float a=start+(end?span:0),cx=x+mid*cosf(a),cy=y+mid*sinf(a);SDL_Vertex cap[35];int ix[144],m=0;cap[0]=(SDL_Vertex){{cx,cy},c,{0,0}};for(int j=0;j<=16;j++){float b=a+(end?0:3.14159265f)+j*3.14159265f/16;for(int k=0;k<2;k++){float d=fmaxf(0,half+(k?.5f:-.5f)*aa);cap[1+j*2+k]=(SDL_Vertex){{cx+cosf(b)*d,cy+sinf(b)*d},k?fade:c,{0,0}};}if(j<16){int q=1+j*2;ix[m++]=0;ix[m++]=q;ix[m++]=q+2;ix[m++]=q;ix[m++]=q+1;ix[m++]=q+2;ix[m++]=q+2;ix[m++]=q+1;ix[m++]=q+3;}}SDL_RenderGeometry(r,NULL,cap,35,ix,m);}
 SDL_SetRenderDrawBlendMode(r,old);
}
static void progress149(float x,float y,float rad,float thick,float p,unsigned col,unsigned base,int segments){
 p=fmaxf(0,fminf(1,p));if(segments<2){arc149(x,y,rad,thick,-1.5707963f,6.2831853f,base);if(p>0)arc149(x,y,rad,thick,-1.5707963f,6.2831853f*p,col);return;}
 float step=6.2831853f/segments;thick=fminf(thick,rad*step*.20f);for(int i=0;i<segments;i++){float a=-1.5707963f+i*step,span=step*.75f;arc149(x,y,rad,thick,a,span,base);float f=fmaxf(0,fminf(1,p*segments-i));if(f>0)arc149(x,y,rad,thick,a,span*f,col);}
}
/* Read the rendered card, preserving the actual artwork and theme luminance. */
static void fadecard149(int group,int k,int active,int animate,int x,int y,int w,int h,unsigned bg,unsigned key){
 static unsigned cached[3][9];static int ready[3][9];
 static float value[3][9];static Uint32 last[3][9];static SDL_Texture *textures[3][9];static int widths[3][9],heights[3][9];static Uint32 *pixels;static size_t capacity;
 Uint32 now=wall_ticks(),dt=now-last[group][k];float target=active?0:1,*v=&value[group][k];
 if(!animate||!last[group][k]||dt>300)*v=target;else if(*v<target)*v=fminf(target,*v+dt/180.f);else *v=fmaxf(target,*v-dt/180.f);last[group][k]=now;if(*v<=0){ready[group][k]=0;return;}
 float sx,sy;SDL_Rect vp;SDL_RenderGetScale(r,&sx,&sy);SDL_RenderGetViewport(r,&vp);SDL_Rect q={(int)roundf((vp.x+x)*sx),(int)roundf((vp.y+y)*sy),(int)roundf(w*sx),(int)roundf(h*sy)};
 int ow,oh;SDL_Texture *bound=SDL_GetRenderTarget(r);if(bound)SDL_QueryTexture(bound,NULL,NULL,&ow,&oh);else SDL_GetRendererOutputSize(r,&ow,&oh);if(q.x<0||q.y<0||q.w<=0||q.h<=0||q.x+q.w>ow||q.y+q.h>oh)return;
 SDL_Texture *oldtex=textures[group][k];if(*v>=1&&ready[group][k]&&cached[group][k]==key&&oldtex&&widths[group][k]==q.w&&heights[group][k]==q.h){SDL_Rect dst={x,y,w,h};SDL_RenderCopy(r,oldtex,NULL,&dst);return;}ready[group][k]=0;
 size_t n=(size_t)q.w*q.h;if(n>capacity){void *a=realloc(pixels,n*4);if(!a)return;pixels=a;capacity=n;}
 if(SDL_RenderReadPixels(r,&q,SDL_PIXELFORMAT_ARGB8888,pixels,q.w*4)<0)return;
 for(size_t i=0;i<n;i++){unsigned c=pixels[i],a=(c>>16)&255,b=(c>>8)&255,d=c&255;float l=(.2126f*a+.7152f*b+.0722f*d)*.85f;unsigned rr=(unsigned)(a+(l-a)* *v),gg=(unsigned)(b+(l-b)* *v),bb=(unsigned)(d+(l-d)* *v);pixels[i]=0xff000000|(rr<<16)|(gg<<8)|bb;}
 SDL_Texture *tex=textures[group][k];if(!tex||widths[group][k]!=q.w||heights[group][k]!=q.h){if(tex)SDL_DestroyTexture(tex);tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,q.w,q.h);textures[group][k]=tex;widths[group][k]=q.w;heights[group][k]=q.h;}if(!tex)return;SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_NONE);if(SDL_UpdateTexture(tex,NULL,pixels,q.w*4)==0){SDL_Rect dst={x,y,w,h};SDL_RenderCopy(r,tex,NULL,&dst);ready[group][k]=*v>=1;cached[group][k]=key;}(void)bg;
}
