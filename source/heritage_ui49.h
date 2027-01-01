#include "heritage49.h"
#include "logo152.h"
static int hp49,hl49=2,ha49=1,hm49=2;
static Uint32 hstart49;
static const char *hpalnames[]={"ARCADE","RETRO CGA","CGA PALETTE 0","AMBER","GREEN","MIDNIGHT","CGA MODE 5","CGA MODE 5 BRIGHT","EGA","C64","GAME BOY","VAPORWAVE","SUNSET"};
static const char *hlogonames[]={"ORIGINAL CGA","MODERN REMIX","TRANSITIONAL"};
static const char *hanimnames[]={"OFF","SUBTLE","FULL"};
static const char *hartnames[]={"ORIGINAL","MODERN","MIXED"};
static const int hpal[13][6]={{0x10131e,0x202c40,0x385875,0xffffff,0x55ffff,0xff55ff},{0,0x171717,0x333333,0xffffff,0x55ffff,0xff55ff},{0,0x172017,0x34402a,0xffff55,0x55ff55,0xff5555},{0x130e05,0x2b1d09,0x654315,0xffcf80,0xffb43b,0xe58a28},{0x05120a,0x10291a,0x235a32,0xb7ffc2,0x55ff77,0x79d990},{0x111827,0x202c40,0x385875,0xe2e8f0,0xa0b5dc,0x9d8bbd},{0,0x171717,0x333333,0xaaaaaa,0x00aaaa,0xaa0000},{0,0x171717,0x333333,0xffffff,0x55ffff,0xff5555},{0x000044,0x000088,0x333399,0xffffff,0x55ffff,0xffff55},{0x241c55,0x40318d,0x6555aa,0xffffff,0xa5a5ff,0xd1b0ff},{0x0f380f,0x306230,0x456e29,0x9bbc0f,0x8bac0f,0xc4d86a},{0x241439,0x39244f,0x56366e,0xffffff,0x01cdfe,0xff71ce},{0x291b35,0x46283e,0x684052,0xffe4bd,0xffc66d,0xff7657}};
static void hprefs49(int save){char *b=SDL_GetBasePath(),p[1024];snprintf(p,sizeof p,"%sAPPEARANCE58.DAT",b?b:"");SDL_free(b);FILE*f=fopen(p,save?"w":"r");if(!f)return;if(save)fprintf(f,"%d %d %d %d\n",hp49,hl49,ha49,hm49);else{int a,b,c,d;if(fscanf(f,"%d%d%d%d",&a,&b,&c,&d)==4&&a>=0&&a<13&&b>=0&&b<4&&c>=0&&c<3&&d>=0&&d<3){hp49=a;hl49=b==3?2:b;ha49=c;hm49=d;}}fclose(f);}
static int hcolor49(int c){const int *p=hpal[hp49];return c==1?p[5]:c==2?p[4]:p[3];}
static int hblend49(int a,int b,float t){int v=0;for(int k=0;k<24;k+=8)v|=((int)(((a>>k)&255)*(1-t)+((b>>k)&255)*t))<<k;return v;}
static void htile49(int i,float x,float y,float scale,float remix){for(int j=0;j<25;j++){int c=heritage_tiles[i].p[j];if(!c)continue;int a=(int)(x+(j%5)*4*scale),b=(int)(y+(j/5)*5*scale),ww=(int)(x+(j%5+1)*4*scale)-a,hh=(int)(y+(j/5+1)*5*scale)-b;int col=hcolor49(c);rect(a,b,ww,hh,col);if(remix>.01f&&ww>=3&&hh>=3){rect(a,b,ww,1,hblend49(col,0xffffff,remix*.65f));rect(a,b+hh-1,ww,1,hblend49(col,0,remix*.48f));}}}
static SDL_Texture *logo154_texture(void){
 static SDL_Texture *tex; if(tex)return tex;
 char *base=SDL_GetBasePath(),path[1024];snprintf(path,sizeof path,"%sfluent3d.rgba",base?base:"");SDL_free(base);
 FILE *f=fopen(path,"rb");if(!f)return NULL;
 unsigned char *pixels=malloc(2816u*2304u*4u),*out=malloc(640u*512u*4u);
 if(!pixels||!out||fread(pixels,4,2816u*2304u,f)!=2816u*2304u){free(pixels);free(out);fclose(f);return NULL;}fclose(f);
 for(int i=0;i<80;i++){int id=logo152_ids[i],c=1;for(int j=0;j<25;j++)if(heritage_tiles[i].p[j]){c=heritage_tiles[i].p[j];break;}
 for(int y=0;y<64;y++)for(int x=0;x<64;x++){unsigned char *d=out+4*((i/10*64+y)*640+i%10*64+x);unsigned a=0,l=0;for(int yy=0;yy<4;yy++)for(int xx=0;xx<4;xx++){unsigned char *p=pixels+4*((id/11*256+y*4+yy)*2816+id%11*256+x*4+xx);a+=p[3];l+=p[3]*(54*p[0]+183*p[1]+19*p[2])/256;}unsigned v=a?55+200*(l/a)/255:0;d[0]=c==2?v*85/255:v;d[1]=c==1?v*85/255:v;d[2]=v;d[3]=a/16;}}
 tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,640,512);if(tex){if(SDL_UpdateTexture(tex,NULL,out,640*4)){SDL_DestroyTexture(tex);tex=NULL;}else{SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(tex,SDL_ScaleModeLinear);}}free(pixels);free(out);return tex;
}
static void hlogo49(int x,int y,float scale,int intro){float t=(wall_ticks()-hstart49)*.001f;for(int i=0;i<80;i++){float f=1,remix=hl49==1?1:0;if(intro&&ha49&&(((heritage_tiles[i].x/24)+(heritage_tiles[i].y/30))&1)){f=fminf(1,fmaxf(0,(t-i*.005f)/(ha49==2?1.5f:1.1f)));f=f*f*(3-2*f);}if(hl49==2&&ha49&&hp49!=1&&hp49!=2)remix=(.5f+.5f*sinf(t*.65f+i*.22f));if(hp49==1||hp49==2)remix=0;float dx=(1-f)*sinf(i*7.1f)*350,dy=(1-f)*cosf(i*3.7f)*150;float xx=x+heritage_tiles[i].x*scale+dx,yy=y+heritage_tiles[i].y*scale+dy;SDL_Texture *lt=intro&&preferred135==2&&pack==2&&art?logo154_texture():NULL;int modern=lt!=NULL;float mix=modern?(ha49?fminf(1,fmaxf(0,(t-2.8f-((i*37)%80)*.025f)/.45f)):1):0;if(mix<1){htile49(i,xx,yy,scale,remix);if(mix>0){SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);int bg=hpal[hp49][0];SDL_SetRenderDrawColor(r,bg>>16,bg>>8,bg,(Uint8)(mix*255));SDL_FRect d={xx,yy,20*scale,25*scale};SDL_RenderFillRectF(r,&d);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);}}if(mix>0){SDL_Rect src={i%10*64,i/10*64,64,64};SDL_FRect d={xx-scale,yy+1.5f*scale,22*scale,22*scale};SDL_SetTextureAlphaMod(lt,(Uint8)(mix*255));SDL_RenderCopyF(r,lt,&src,&d);SDL_SetTextureAlphaMod(lt,255);}}}
static void hcenter49(int y,int z,const char*s,int c){fittext131(16,y,1248,7*z,z,s,c,1);}
#include "brand50.h"
static void hbrand50(void){
 const int *p=hpal[hp49]; static SDL_Texture *tex=NULL;
 if(!tex){Uint32 pixels[BRAND_W*BRAND_H];for(int i=0;i<BRAND_W*BRAND_H;i++)pixels[i]=brand50_mask[i]?0xffffffffu:0;tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,BRAND_W,BRAND_H);if(tex){SDL_UpdateTexture(tex,NULL,pixels,BRAND_W*4);SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_BLEND);}}
 float t=(wall_ticks()-hstart49)*.001f, phase=fmodf(t,12.f), pulse=ha49&&phase<3.f?sinf(phase*3.14159265f/3.f):0;int col=p[3];if(ha49&&hl49!=0)col=hblend49(col,phase<1.5f?p[4]:p[5],pulse);float sz=52+4*pulse;SDL_FRect dst={1190-sz/2,630-sz/2-4*pulse,sz,sz};if(tex){SDL_SetTextureColorMod(tex,(col>>16)&255,(col>>8)&255,col&255);SDL_RenderCopyExF(r,tex,NULL,&dst,ha49==2?pulse*18:ha49==1?pulse*8:0,NULL,SDL_FLIP_NONE);}text(1124,675,2,"4AM.ORG/99",p[3]);
}
/* Exact original silhouette, shaded as a raised collectible. */
static void aboutthing74(int selected){
 static SDL_Texture *tex[3];float t=ha49?wall_ticks()*.001f:0;int style=selected&&ha49?((int)(t/5)%3):0;
 if(!tex[style]){Uint32 px[BRAND_W*BRAND_H];int base[]={0xc8d7e6,0xe8b44c,0x69d9e5};for(int y=0;y<BRAND_H;y++)for(int x=0;x<BRAND_W;x++){int i=y*BRAND_W+x;int c=base[style];if(!brand50_mask[i]){px[i]=0;continue;}float shine=.15f+.25f*sinf(y*.23f);c=hblend49(c,shine>0?0xffffff:0,fabsf(shine));if(!x||!y||!brand50_mask[i-1]||!brand50_mask[i-BRAND_W])c=hblend49(c,0xffffff,.65f);if(x==BRAND_W-1||y==BRAND_H-1||!brand50_mask[i+1]||!brand50_mask[i+BRAND_W])c=hblend49(c,0,.35f);px[i]=0xff000000u|c;}tex[style]=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,BRAND_W,BRAND_H);if(tex[style]){SDL_UpdateTexture(tex[style],NULL,px,BRAND_W*4);SDL_SetTextureBlendMode(tex[style],SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(tex[style],SDL_ScaleModeLinear);}}
 SDL_Texture *a=tex[style];if(!a)return;float wave=selected&&ha49?sinf(t*1.4f):0;SDL_FRect dst={105,32+wave*7,210,210};double angle=wave*9;SDL_SetTextureColorMod(a,0,0,0);SDL_SetTextureAlphaMod(a,100);SDL_FRect shadow=dst;shadow.x+=5;shadow.y+=8;SDL_RenderCopyExF(r,a,NULL,&shadow,angle,NULL,SDL_FLIP_NONE);SDL_SetTextureColorMod(a,255,255,255);SDL_SetTextureAlphaMod(a,255);SDL_RenderCopyExF(r,a,NULL,&dst,angle,NULL,SDL_FLIP_NONE);
}
static void hborder68(void){
 float t=ha49?(wall_ticks()-hstart49)*.001f:0;
 for(int i=0;i<22;i++){int id=(i*17+4)%99;float x,y;
 if(i<9){x=65+i*144;y=48;}else if(i<17){x=65+(i-9)*144;y=665;}else if(i<20){x=42;y=190+(i-17)*150;}else{x=1238;y=190+(i-20)*150;}
 float wave=sinf(t*.9f+i*1.7f),sz=65+12*(i%3);int st=ha49?((int)(t/5+i)%4):0;int styles[]={0,10,11,14};int native=pack==2&&*windows_name(id);SDL_Texture *tex=native?art:arcade;int tile=native?256:128;
 if(native&&styles[st]){SDL_Texture *v=style_texture(styles[st]);if(v)tex=v;}
 if(tex){SDL_Rect src={id%11*tile,id/11*tile,tile,tile};SDL_FRect dst={x-sz/2,y-sz/2+wave*(ha49==2?12:5),sz,sz};SDL_SetTextureAlphaMod(tex,45+i%4*10);SDL_SetTextureColorMod(tex,255,255,255);SDL_RenderCopyExF(r,tex,&src,&dst,(i%5-2)*12+wave*(ha49==2?18:7),NULL,SDL_FLIP_NONE);SDL_SetTextureAlphaMod(tex,255);}
 }
}
static void htitle49(void){const int*p=hpal[hp49];rect(0,0,1280,720,p[0]);hborder68();hlogo49(197,175,1.30f,1);hcenter49(455,5,"A R C A D E",p[3]);rect(480,540,320,60,p[1]);rect(480,540,320,2,p[4]);hcenter49(559,3,"GET STARTED",p[4]);hbrand50();}
static void hpanel51(int x,int y,int w0,int h,int selected,int theme){
 const int*p=hpal[hp49];int bg=selected?p[2]:p[1];rect(x,y,w0,h,bg);SDL_Rect clip={x,y,w0,h};SDL_RenderSetClipRect(r,&clip);
 float t=ha49?(wall_ticks()-hstart49)*.001f:0;int retro=hp49==1||hp49==2||hm49==0;
 for(int j=0;j<6;j++){int id=(theme*13+j*17)%99;float sz=h*(.65f+.23f*(j%3)),xx=x+w0*(.48f+.095f*j),yy=y+h*(.08f+.30f*(j%3))-sz*.25f;float wave=ha49?sinf(t*.6f+j+theme):0;yy+=wave*(ha49==2?8:3);int alpha=selected?100:55;
 if(retro||(hm49==2&&j==5)){int k=(theme*11+j*7)%80;for(int z=0;z<25;z++){int c=heritage_tiles[k].p[z];if(c)rect((int)(xx+z%5*sz/5),(int)(yy+z/5*sz/5),(int)(sz/5+1),(int)(sz/5+1),hblend49(bg,hcolor49(c),alpha/255.f));}}
 else {int styles[]={0,10,11,14,0,3};int st=styles[j];int native=pack&&*windows_name(id);SDL_Texture*tex=native?art:arcade;if(native&&pack==2&&st&&style_texture(st))tex=style_texture(st);if(tex){int tile=native?256:128;SDL_Rect src={id%11*tile,id/11*tile,tile,tile};SDL_FRect dst={xx,yy,sz,sz};SDL_SetTextureAlphaMod(tex,alpha);SDL_SetTextureColorMod(tex,255,255,255);SDL_RenderCopyExF(r,tex,&src,&dst,(j%3-1)*22+wave*6,NULL,SDL_FLIP_NONE);SDL_SetTextureAlphaMod(tex,255);}}
 }SDL_RenderSetClipRect(r,NULL);rect(x,y,4,h,selected?p[4]:hblend49(bg,p[5],.35f));}
/* P053: continuous cover positions, shared drawing and hit testing. */
static const int fall_order[10]={0,1,2,9,3,4,5,6,7,8};
static int fall_slot(int id){for(int i=0;i<10;i++)if(fall_order[i]==id)return i;return 0;}
static float flowpos=-1;
static Uint32 flowtick;
static int floworder[10],flowcount;
static SDL_FPoint flowquad[10][4];
static int flowhit(int x,int y){for(int j=flowcount-1;j>=0;j--){int i=floworder[j],ok=1;for(int k=0;k<4;k++){SDL_FPoint a=flowquad[i][k],b=flowquad[i][(k+1)%4];if((b.x-a.x)*(y-a.y)-(b.y-a.y)*(x-a.x)<0)ok=0;}if(ok)return i;}return -1;}
static SDL_FPoint project54(float u,float v,float d){float f=fminf(1,fabsf(d)),angle=-copysignf(f*0.98f,d),x=(u-.5f)*420,y=(v-.5f)*350,z=x*sinf(angle),scale=(1-.13f*f)/(1+z/650.f);float ui=ui_bound131(factor130(),.75f,1.16f);return (SDL_FPoint){640+(d*270+x*cosf(angle)*scale)*ui,365+y*scale*ui};}
/* Resolve current pack by identity, not a fixed slot. Missing objects use the original atlas. */
static void trophy58(int x,int y,float scale){
 const char *wanted[]={"CROWN","DIAMOND","MEDAL","TROPHY"};int fallback[]={53,2,55,54};
 int xx[]={0,260,250,95},yy[]={65,70,180,5},sz[]={160,155,100,235};
 for(int j=0;j<4;j++){int id=-1; if(pack)for(int k=0;k<99;k++)if(!SDL_strcasecmp(windows_name(k),wanted[j])){id=k;break;}
 int native=id>=0;if(!native)id=fallback[j];SDL_Texture*tex=native?art:arcade;if(native&&pack==2&&style_texture(j==1?14:11))tex=style_texture(j==1?14:11);if(!tex)continue;int tile=native?256:128;SDL_Rect src={id%11*tile,id/11*tile,tile,tile};SDL_FRect dst={x+xx[j]*scale,y+yy[j]*scale,sz[j]*scale,sz[j]*scale};SDL_SetTextureColorMod(tex,255,255,255);SDL_SetTextureAlphaMod(tex,255);SDL_RenderCopyExF(r,tex,&src,&dst,ha49?5*sinf(wall_ticks()*.001f+j):0,NULL,SDL_FLIP_NONE);}}
/* Independent Quick focus demo; never called by submenu artwork. */
#include "quick62.h"
#include "classic71.h"
static void quickfocus59(float opacity){(void)opacity;static QDemo64 d; qpreview64(&d,4,0,1,1,(SDL_Rect){15,30,390,219});}
/* P060: independent focus-only previews. Shared miniature HUD geometry. */
static void focusbg60(void){SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderDrawColor(r,8,15,28,220);SDL_Rect bg={67,25,286,240};SDL_RenderFillRect(r,&bg);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);}
static void classicfocus60(int custom){
 static Game demos[2];static Uint32 tick[2],seed=600;static int variant=0;static float px[2],py[2];int k=custom!=0;Game*d=&demos[k];Uint32 now=wall_ticks();const int*p=hpal[hp49];
 if(!tick[k]||now-tick[k]>2500||(d->done&&now-tick[k]>900)){int sizes[]={5,7,11};start(d,custom?sizes[variant++%3]:11,1,custom?2:1,++seed);tick[k]=now;px[k]=py[k]=0;}
 int goal=-1;for(int i=0;i<d->w*d->h;i++)if(!d->c[0][i].found&&d->c[0][i].id==d->target){goal=i;break;}
 if(ha49&&goal>=0&&now-tick[k]>=650){pick(d,goal);tick[k]=now;}
 focusbg60();int pitch=224/d->w;if(224/d->h<pitch)pitch=224/d->h;int x0=76+(224-pitch*d->w)/2,y0=34+(224-pitch*d->h)/2;
 for(int i=0;i<d->w*d->h;i++){int x=x0+i%d->w*pitch,y=y0+i/d->w*pitch;rect(x,y,pitch-1,pitch-1,p[2]);if(!d->c[0][i].found)icon(x+2,y+2,pitch-5,d->c[0][i]);}
 if(goal>=0){px[k]+=(goal%d->w-px[k])*.16f;py[k]+=(goal/d->w-py[k])*.16f;int x=x0+(int)(px[k]*pitch),y=y0+(int)(py[k]*pitch);rect(x,y,pitch,2,p[4]);rect(x,y+pitch-2,pitch,2,p[4]);rect(x,y,2,pitch,p[4]);rect(x+pitch-2,y,2,pitch,p[4]);text(305,42,1,"TARGET",p[3]);if(!d->done)icon(304,65,40,(Cell){d->target,0,0,0});}char q[16];snprintf(q,sizeof q,"%d",d->total);text(305,140,2,q,p[4]);text(310,160,1,"LEFT",p[3]);}
/* Render the real gameplay layout into a 16:9 preview target. */
static SDL_Texture *previewtarget127(void){static SDL_Texture *t; if(!t)t=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,1280,720);return t;}
static int previewbegin127(SDL_Texture **old){SDL_Texture*t=previewtarget127();if(!t)return 0;*old=SDL_GetRenderTarget(r);if(SDL_SetRenderTarget(r,t))return 0;SDL_RenderSetLogicalSize(r,1280,720);SDL_RenderSetClipRect(r,NULL);rect(0,0,1280,720,0x101522);return 1;}
static void previewend127(SDL_Texture *old){SDL_SetRenderTarget(r,old);SDL_RenderSetLogicalSize(r,420,350);SDL_Rect dst={15,30,390,219};SDL_RenderCopy(r,previewtarget127(),NULL,&dst);}
/* P188: one swap, three gravity-linked matches; independent of live gameplay. */
static const unsigned char demo188[5][24]={
{3,1,3,0,3,0,2,1,0,2,4,4,4,3,3,4,3,1,3,1,0,0,3,2},
{3,1,3,0,3,0,2,1,0,2,4,4,4,3,3,3,4,1,3,1,0,0,3,2},
{3,0,2,1,3,0,2,1,3,0,4,4,4,1,0,2,4,1,3,1,0,0,3,2},
{3,4,2,1,3,0,2,2,3,0,4,4,4,0,0,2,4,1,3,0,0,0,3,2},
{3,0,4,0,3,0,2,4,2,1,4,4,4,2,3,0,4,1,3,0,0,2,3,2}};
static const signed char origin188[3][24]={
{0,-1,-1,-1,0,0,1,0,0,0,1,1,2,1,1,1,2,2,3,3,3,3,3,3},
{0,-3,0,0,0,0,1,-2,1,1,1,1,2,-1,2,2,2,2,3,0,3,3,3,3},
{0,-1,-1,-1,0,0,1,0,0,0,1,1,2,1,1,1,2,2,3,2,2,2,3,3}};
static const char *matchcaption189="SWAP TWO NEIGHBOURING THINGS";
static void matchfocus60(void){
 const int *p=hpal[hp49];static Uint32 last,start;Uint32 now=wall_ticks();if(!last||now-last>300||!ha49)start=now;last=now;
 unsigned t=ha49?(now-start)%16600:0;int board=0,a=-1,b=-1,drop=-1;unsigned mask=0;float u=0,shrink=1;const char *label="SWAP TWO NEIGHBOURING THINGS";
 if(t<2200){a=15;b=16;u=fmaxf(0,(t-1500)/700.f);}
 else if(t<4100){board=1;mask=57344;shrink=1-fmaxf(0,(t-3400)/700.f);label="MATCH 3 TO COLLECT";}
 else if(t<6000){board=2;drop=0;u=fmaxf(0,(t-4900)/1100.f);label="NEW THINGS FALL";}
 else if(t<7900){board=2;mask=532608;shrink=1-fmaxf(0,(t-7200)/700.f);label="CHAIN REACTION!";}
 else if(t<10100){board=3;drop=1;u=fmaxf(0,(t-8700)/1400.f);label="NEW THINGS FALL";}
 else if(t<12000){board=3;mask=3670016;shrink=1-fmaxf(0,(t-11300)/700.f);label="FINAL CASCADE!";}
 else if(t<13900){board=4;drop=2;u=fmaxf(0,(t-12800)/1100.f);label="NEW THINGS FALL";}
 else{board=4;label="3 MATCHES FROM 1 SWAP";}
 u=u*u*(3-2*u);rect(0,0,420,278,p[0]);SDL_Rect clip={18,15,384,248};SDL_RenderSetClipRect(r,&clip);
 for(int i=0;i<24;i++){int x=18+i%6*64,y=15+i/6*62;rect(x+1,y+1,62,60,p[2]);if(i==a||i==b||((mask>>i)&1)){rect(x+1,y+1,62,60,p[4]);rect(x+4,y+4,56,54,p[2]);}}
 for(int i=0;i<24;i++){float x=i%6,y=i/6;if(i==a||i==b){int j=i==a?b:a;x+=(j%6-x)*u;y+=(j/6-y)*u;}if(drop>=0)y=origin188[drop][i]+(y-origin188[drop][i])*u;float sz=54*((mask>>i)&1?shrink:1);if(sz>0)icon_angle(18+x*64+(64-sz)/2,15+y*62+(62-sz)/2,sz,(Cell){(int[]){13,25,37,51,93}[demo188[board][i]],0,0,0},0);}
 SDL_RenderSetClipRect(r,NULL);if(menu==2)matchcaption189=label;
 /* Fade through the menu background at the loop boundary. */
 if(ha49&&(t>16100||t<350)){float alpha=t>16100?(t-16100)/500.f:1-t/350.f;SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderDrawColor(r,(p[0]>>16)&255,(p[0]>>8)&255,p[0]&255,(Uint8)(alpha*255));SDL_Rect z={0,0,420,278};SDL_RenderFillRect(r,&z);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);}
}
static void scatterfocus60(void){
 static Scatter demo;static Uint32 seen,tick;Uint32 now=wall_ticks();if(!seen||now-seen>2500||!demo.total){scatter_start(&demo,690,0,2);tick=now;}seen=now;
 if(ha49&&now-tick>1000){for(int i=0;i<demo.n;i++)if(!demo.a[i].found&&demo.a[i].id==demo.target){scatter_pick(&demo,demo.a[i].x,demo.a[i].y,now);break;}tick=now;}
 SDL_Texture *old;if(!previewbegin127(&old))return;
 /* Independent scrolling sample world; shared artwork and actual floating HUD. */
 rugtextures();int surf=surface%10;float zoom=.85f,ox=640-demo.w*zoom*.5f+(ha49?sinf(now*.00035f)*180:0),oy=360-demo.h*zoom*.5f;rect(0,0,1280,720,0x405b59);if(cloths[surf])for(int y=0;y<2160;y+=512)for(int x=0;x<3840;x+=512){SDL_Rect src={0,0,x+512>3840?3840-x:512,y+512>2160?2160-y:512};SDL_FRect dst={ox+x*zoom,oy+y*zoom,src.w*zoom,src.h*zoom};SDL_RenderCopyF(r,cloths[surf],&src,&dst);}for(int i=0;i<demo.n;i++){Thing *a=&demo.a[i];if(a->found)continue;float sz=a->s*zoom,xx=ox+a->x*zoom,yy=oy+a->y*zoom;if(xx+sz<0||xx-sz>1280||yy+sz<0||yy-sz>720)continue;icon_angle(xx-sz/2,yy-sz/2,sz,(Cell){a->id,0,a->style,0},a->angle);}
 Scatter saved=rug;int oldhi=hi,oldhidden=hidden,olddetail=detail,oldexp=experience90,oldbad=badidx;unsigned oldfound=found90;HudProfile profile=hp[0];float oldhx=hx,oldhy=hy,oldhw=hw,oldhh=hh,oldhs=hs;
 rug=demo;hi=0;hp[0]=(HudProfile){1280,720,100,85,1,0,1,0};hidden=0;detail=-1;experience90=2;badidx=-1;found90=demo.n-demo.total;hs=1;hw=180;hh=230;hx=1088;hy=12;huddraw(now);
 rug=saved;hi=oldhi;hp[0]=profile;hidden=oldhidden;detail=olddetail;experience90=oldexp;badidx=oldbad;found90=oldfound;hx=oldhx;hy=oldhy;hw=oldhw;hh=oldhh;hs=oldhs;previewend127(old);
}
/* P122: lossless original images; textures are temporary so renderer resets are safe. */
static void aboutimage122(int n,Uint8 alpha){
 char name[64],path[1024]; snprintf(name,sizeof name,"ABOUT122_%d.bmp",n); char *base=SDL_GetBasePath(); snprintf(path,sizeof path,"%s%s",base?base:"",name); SDL_free(base);
 static SDL_Surface *images[4]; static int tried[4]; if(!tried[n]){tried[n]=1;images[n]=SDL_LoadBMP(path);} SDL_Surface *s=images[n]; if(!s)return;
 SDL_Texture *t=SDL_CreateTextureFromSurface(r,s); if(!t)return; SDL_SetTextureScaleMode(t,SDL_ScaleModeNearest); SDL_SetTextureBlendMode(t,SDL_BLENDMODE_BLEND); SDL_SetTextureAlphaMod(t,alpha);
 float k=fminf(624.f/s->w,400.f/s->h); int w=(int)(s->w*k),h=(int)(s->h*k); SDL_Rect dst={50+(624-w)/2,180+(400-h)/2,w,h}; SDL_RenderCopy(r,t,NULL,&dst);SDL_DestroyTexture(t);
}
static unsigned aboutstart122,aboutlast122;
static void room58(int about){const int*p=hpal[hp49];rect(0,0,1280,720,p[0]);hcenter49(65,5,about?"ABOUT":"TROPHY ROOM",p[3]);if(about){unsigned now=wall_ticks();if(!aboutlast122||now-aboutlast122>500)aboutstart122=now;aboutlast122=now;unsigned elapsed=now-aboutstart122;
 int n=(elapsed/5000)%4; unsigned t=elapsed%5000; text(45,140,2,"ORIGINAL 99THINGS! FOR MS-DOS",p[3]);rect(42,172,640,416,p[4]);rect(46,176,632,408,0);aboutimage122(n,255);if(ha49&&t>=4400)aboutimage122((n+1)%4,(Uint8)((t-4400)*255/600));
 text(50,602,2,"8088 / 256KB RAM / 4-COLOR CGA",p[4]);text(50,630,2,"4AM.ORG/99",p[4]);for(int i=0;i<4;i++)rect(590+i*22,605,12,5,i==n?p[4]:p[2]);
 text(710,140,2,"99 THINGS! ARCADE " BUILD107,p[4]);
 text(710,176,2,"A REMIX OF THE MS-DOS GAME,",p[3]);text(710,198,2,"WHICH ITSELF WAS INSPIRED BY",p[3]);text(710,220,2,"KLICKTOCK'S LITTLE THINGS",p[3]);text(710,242,2,"AND DOODLE FIND.",p[3]);text(710,272,2,"WWW.KLICKTOCK.COM",p[4]);
 SDL_Rect old,clip={710,320,530,300};SDL_bool had=SDL_RenderIsClipEnabled(r);SDL_RenderGetClipRect(r,&old);SDL_RenderSetClipRect(r,&clip);
 const char *credits[]={"99THINGS! ARCADE WAS DEVELOPED USING","OPENAI CHATGPT AND IS A FUN EXPERIMENT","IN ADAPTING A GAME I ORIGINALLY WROTE","IN QUICKBASIC TO A MODERN WINDOWS","PLATFORM. IT IS NOT INTENDED TO BE A","SERIOUS COMMERCIAL RELEASE. THE GAME","IS RELEASED AS PUBLIC DOMAIN AND","WILL ALWAYS BE FREE.","","THIRD-PARTY ASSETS RETAIN THEIR LICENSES.","","ARTWORK / SOFTWARE","MICROSOFT FLUENT EMOJI - MIT","STB VORBIS - MIT / SEAN BARRETT","SDL2 - ZLIB LICENSE","","MUSIC - CC0","SHEETWISE STUDIO / SOFT ROOMS","VELVET HOUR","FLOATING MENU","LANTERN STEPS","RAIN ON GLASS","CORNER SHOP","DEEP CELLAR","SUNDAY WALK","HOMEWARD","","ABSTRACTION / TALLBEARD STUDIOS","2025-11-12","2025-11-13","2025-11-19","2025-11-23","2025-11-26","2025-12-03","2025-12-11 BREAKDOWN","2025-12-11 PIANO BREAK","2025-12-17 CHILL","2025-12-17 SOFT","","SOUND EFFECTS","FREE SFX LIBRARY / ROBJ1925","CC0 / PUBLIC DOMAIN / UNLICENSE","JINGLESCRIPT-SFX","KENNEY-INTERFACE-SOUNDS","LAVENDER-CC0-SOUNDS","P031","PLINKFX","PLOPSND","SFX-KIT","SOUNDKIT","STARGATE-SAMPLE-PACK","HUMPBACK WHALE / WIKIMEDIA COMMONS","ORIGINAL PROCEDURAL GAME SOUNDS","","FULL NOTICES IN LICENSES","THANK YOU FOR PLAYING"}; int count=sizeof credits/sizeof credits[0];int period=count*26+52;int off=(elapsed/90)%period;for(int j=0;j<2;j++)for(int i=0;i<count;i++)text(710,330+i*26-off+j*period,2,credits[i],i==0||i==7||i==11||i==16?p[4]:p[3]);SDL_RenderSetClipRect(r,had?&old:NULL);}else{trophy58(680,170,1.2f);text(100,200,3,"PERSONAL RECORDS",p[4]);text(100,250,2,"RECORD TRACKING COMING SOON",p[3]);text(100,350,3,"ACHIEVEMENTS",p[4]);text(100,400,2,"MEDALS / SMALL / BIG TROPHIES",p[3]);text(100,450,2,"COMING SOON",p[3]);}hcenter49(650,3,"BACK",p[4]);}
static void hmenu49(void){
 const int*p=hpal[hp49];const char*items[]={"QUICK THINGS","99THINGS","MATCH THINGS","SCATTER THINGS","CUSTOM","TROPHY ROOM","SETTINGS","ABOUT","EXIT","FALLING THINGS"};const char*desc[]={"SMALL BOARDS. QUICK DISCOVERIES.","THE ORIGINAL CHALLENGE","SWAP, LINE UP 3+ TO COLLECT","EXPLORE, DISCOVER AND UNWIND","CREATE YOUR OWN CHALLENGE","RECORDS AND ACHIEVEMENTS","ADJUST GAME SETTINGS","CREDITS AND INFORMATION","UNTIL NEXT TIME","ENDLESS ARCADE CHALLENGE"};
 Uint32 now=wall_ticks();float dt=fminf(.1f,(now-flowtick)*.001f);if(flowpos<0||now-flowtick>500||!ha49)flowpos=fall_slot(menu);else flowpos+=(fall_slot(menu)-flowpos)*(1-expf(-dt*12));flowtick=now;
 rect(0,0,1280,720,p[0]);hlogo49(351,15,.85f,0);flowcount=0;
 /* Paint farthest first, then nearer covers. Side covers narrow and taper. */
 int used[10]={0};for(int j=0;j<10;j++){int i=-1;float distfar=-1;for(int k=0;k<10;k++)if(!used[k]&&fabsf(fall_slot(k)-flowpos)>distfar){i=k;distfar=fabsf(fall_slot(k)-flowpos);}used[i]=1;if(distfar>2.6f)continue;float d=fall_slot(i)-flowpos;int selected=i==menu;static SDL_Texture *cover=NULL;if(!cover)cover=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,420,350);if(!cover)continue;
 SDL_Texture *old=SDL_GetRenderTarget(r);SDL_RenderSetClipRect(r,NULL);SDL_SetRenderTarget(r,cover);SDL_RenderSetLogicalSize(r,420,350);int anim_saved=ha49;if(!selected)ha49=0;hpanel51(0,0,420,350,selected,i);if(i==9){rect(0,0,420,278,p[1]);for(int k=0;k<12;k++)icon(12+(k%4)*100,12+(k/4)*86,64,(Cell){(k*17+9)%99,0,0,0});}if(i==7)aboutthing74(selected);if(i==6){rect(0,0,420,278,p[1]);for(int k=0;k<3;k++){rect(35,75+k*60,100,5,p[2]);rect(55+k*22,66+k*60,12,23,p[4]);}icon_angle(145,44,210,(Cell){54,0,0,0},ha49&&selected?sinf(now*.002f)*9:0);}if(i==5){rect(0,0,420,350,p[1]);trophy58(0,0,1);}if(i==2)matchfocus60();if(selected&&fabsf(d)<.35f){switch(i){case 0:quickfocus59(1);break;case 1:{static QDemo64 d;preview71(&d,1,1,1,2,(SDL_Rect){15,30,390,219});break;}case 2:break;case 3:scatterfocus60();break;case 4:classicfocus60(1);break;}}int bg=selected?p[2]:p[1];SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);for(int k=0;k<72;k++){SDL_SetRenderDrawColor(r,(bg>>16)&255,(bg>>8)&255,bg&255,(Uint8)(k*255/71));SDL_RenderDrawLine(r,0,278+k,419,278+k);}SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);text((420-(int)strlen(items[i])*18)/2,308,3,items[i],p[3]);if(selected){rect(0,0,420,3,p[4]);rect(0,347,420,3,p[4]);rect(417,0,3,350,p[4]);rect(0,0,3,350,p[4]);}ha49=anim_saved;fadecard149(2,i,selected,ha49,0,0,420,350,p[0],hp49+16*pack+64*hm49+256*(int)(factor130()*100));SDL_SetRenderTarget(r,old);SDL_RenderSetLogicalSize(r,1280,720);
 flowquad[i][0]=project54(0,0,d);flowquad[i][1]=project54(1,0,d);flowquad[i][2]=project54(1,1,d);flowquad[i][3]=project54(0,1,d);floworder[flowcount++]=i;
 /* Subdivide to approximate perspective-correct texture interpolation. */
 SDL_Vertex v[66];int ix[192];Uint8 shade=(Uint8)(255-65*fminf(1,fabsf(d)));for(int k=0;k<=32;k++)for(int j=0;j<2;j++){float u=k/32.f;v[k*2+j]=(SDL_Vertex){project54(u,j,d),{shade,shade,shade,255},{u,j}};}for(int k=0;k<32;k++){int a=k*2;int q[6]={a,a+2,a+1,a+1,a+2,a+3};memcpy(ix+k*6,q,sizeof q);}SDL_RenderGeometry(r,cover,v,66,ix,192);

 }
 hcenter49(570,2,menu==2?matchcaption189:desc[menu],p[4]);for(int i=0;i<10;i++){int sz=i==menu?12:6;rect(640+(fall_slot(i)-4.5f)*25-sz/2,615-sz/2,sz,sz,i==menu?p[4]:p[2]);}
}
static void hsettings51(int dev){const int*p=hpal[hp49];const char*normal[]={"APPEARANCE","AUDIO","DISPLAY","DEVELOPER OPTIONS","BACK"};const char*tools[]={"STYLE LAB","AUDIO LAB","MUSIC LAB","ARTWORK CATALOGUE","REBUILD ARTWORK","CHANGE ARTWORK PACK","GRAPHICS LAB","BACK"};rect(0,0,1280,720,p[0]);text(80,45,5,dev?"DEVELOPER OPTIONS":"SETTINGS",p[3]);for(int i=0;i<(dev?8:5);i++){int y=115+i*(dev?72:80);hpanel51(160,y,960,dev?64:72,i==sel,i+8);text(185,y+23,3,dev?tools[i]:normal[i],p[3]);}}
static void happ49(void){const int*p=hpal[hp49];rect(0,0,1280,720,p[0]);hlogo49(351,15,.85f,0);const char*labels[]={"MENU PALETTE","LOGO ARTWORK","ANIMATION","MENU ARTWORK","BACK"};const char*values[]={hpalnames[hp49],hlogonames[hl49],hanimnames[ha49],hartnames[hm49],""};for(int i=0;i<5;i++){int y=190+i*90;hpanel51(100,y,1080,75,i==sel,i+15);text(120,y+25,3,labels[i],p[3]);text(650,y+25,3,values[i],p[4]);}}
static void hmatch52(void){const int*p=hpal[hp49];char q[80];rect(0,0,1280,720,p[0]);text(70,45,5,"MATCH THINGS",p[3]);text(70,100,2,"SWAP, LINE UP 3+ TO COLLECT",p[4]);for(int i=0;i<5;i++){int y=140+i*80;hpanel51(70,y,580,70,i==msel,i+2);if(i==0)snprintf(q,sizeof q,"DIFFICULTY: %s",names[mdiff]);if(i==1)snprintf(q,sizeof q,"%s",mchallenge?"SINGLE PUZZLE":"ENDLESS");if(i==2)snprintf(q,sizeof q,"SEED: %u",mseed);if(i==3)snprintf(q,sizeof q,"PLAY");if(i==4)snprintf(q,sizeof q,"BACK");text(90,y+22,3,q,p[3]);}for(int i=0;i<2;i++){int y=140+i*120,selected=mchallenge==!i,bg=selected?p[2]:p[1];rect(680,y,530,110,bg);SDL_Rect clip={680,y,530,110};SDL_RenderSetClipRect(r,&clip);float t=ha49?wall_ticks()*.001f:0;int ids[2]={i?37:93,i?98:51};for(int j=0;j<2;j++){int id=ids[j],st=hp49==1||hp49==2?0:(ha49?(int)(t/4+j)%4:0);SDL_Texture*tex=pack&&*windows_name(id)?art:arcade;int tile=tex==art?256:128;if(tex==art&&pack==2&&st&&style_texture(st))tex=style_texture(st);if(tex){SDL_Rect src={id%11*tile,id/11*tile,tile,tile};SDL_FRect dst={1000+j*85,y-8+4*sinf(t+j),125,125};SDL_SetTextureAlphaMod(tex,selected?150:80);SDL_RenderCopyExF(r,tex,&src,&dst,ha49?8*sinf(t*.6f+j):0,NULL,SDL_FLIP_NONE);SDL_SetTextureAlphaMod(tex,255);}}if(!i){rect(1100,y+46,84,34,p[0]);snprintf(q,sizeof q,"%03d",ha49?(int)t%1000:42);text(1115,y+53,3,q,p[4]);}SDL_RenderSetClipRect(r,NULL);rect(680,y,4,110,selected?p[4]:p[5]);text(700,y+20,3,i?"ENDLESS":"SINGLE PUZZLE",p[3]);text(700,y+62,2,i?"UNTIMED / UNLIMITED MOVES":"TIMED / MOVE ALLOWANCE",p[4]);}text(690,410,2,mchallenge?"COMPLETE ALL THREE OBJECTIVES":"NEW OBJECTIVES AS YOU COLLECT",p[3]);text(690,445,2,mchallenge?"WITHIN YOUR MOVE ALLOWANCE":"PLAY AT YOUR OWN PACE",p[3]);}
