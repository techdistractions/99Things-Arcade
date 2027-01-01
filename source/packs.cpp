#include <cmath>
#include <SDL.h>
#include <windows.h>
#include <gdiplus.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <string>
#include "curated.h"
using namespace Gdiplus;
static char names[2][99][64], sources[2][99][128];static unsigned ids[2][99];static int active=1;
extern "C" void set_active(int p){active=p;}
extern "C" const char *windows_name(int i){return names[active-1][i];}
extern "C" const char *windows_source(int i){return sources[active-1][i];}
extern "C" unsigned windows_id(int i){return ids[active-1][i];}
extern "C" void windows_rename(int i,const char*n){SDL_strlcpy(names[active-1][i],n,64);}
extern "C" void windows_exclude(int){}
extern "C" void windows_open_catalogue(){}
static const struct {unsigned cp;const char*name;} emoji[]={
{0x1f419,"OCTOPUS"},{0x1f681,"HELICOPTER"},{0x1f34d,"PINEAPPLE"},{0x1f3b8,"GUITAR"},{0x1f98b,"BUTTERFLY"},{0x1f9f2,"MAGNET"},{0x1f69c,"TRACTOR"},{0x1f344,"MUSHROOM"},{0x1f99c,"PARROT"},{0x1f3ba,"TRUMPET"},{0x1f6f4,"SCOOTER"},{0x1f52d,"TELESCOPE"},{0x1f436,"DOG"},{0x1f408,"CAT"},{0x1f407,"RABBIT"},{0x1f422,"TURTLE"},{0x1f40d,"SNAKE"},{0x1f438,"FROG"},{0x1f980,"CRAB"},{0x1f41d,"BEE"},{0x1f41e,"LADYBUG"},{0x1f418,"ELEPHANT"},{0x1f40b,"WHALE"},{0x1f335,"CACTUS"},{0x1f334,"PALM TREE"},{0x1f33b,"SUNFLOWER"},{0x1f34e,"APPLE"},{0x1f347,"GRAPES"},{0x1f349,"WATERMELON"},{0x1f955,"CARROT"},{0x1f354,"BURGER"},{0x1f355,"PIZZA"},{0x1f366,"ICE CREAM"},{0x1f369,"DOUGHNUT"},{0x1f9c0,"CHEESE"},{0x1f35e,"BREAD"},{0x1f95a,"EGG"},{0x1f375,"TEA"},{0x1f37f,"POPCORN"},{0x1f680,"ROCKET"},{0x1f697,"CAR"},{0x1f68c,"BUS"},{0x1f682,"TRAIN"},{0x26f5,"SAILBOAT"},{0x1f6b2,"BICYCLE"},{0x1f3c0,"BASKETBALL"},{0x26bd,"FOOTBALL"},{0x1f3be,"TENNIS"},{0x1f3b3,"BOWLING"},{0x1f3c6,"TROPHY"},{0x1f3af,"DARTBOARD"},{0x1f3b2,"DICE"},{0x1f3ae,"GAMEPAD"},{0x1f528,"HAMMER"},{0x1f527,"WRENCH"},{0x2702,"SCISSORS"},{0x1f511,"KEY"},{0x1f512,"PADLOCK"},{0x1f4a1,"LIGHT BULB"},{0x1f526,"FLASHLIGHT"},{0x1f9f9,"BROOM"},{0x1f9fc,"SOAP"},{0x1f9fd,"SPONGE"},{0x1f6bf,"SHOWER"},{0x1f6aa,"DOOR"},{0x1f3e0,"HOUSE"},{0x1f4f7,"CAMERA"},{0x1f4fb,"RADIO"},{0x1f4fa,"TELEVISION"},{0x1f4bb,"LAPTOP"},{0x1f4f1,"PHONE"},{0x1f50b,"BATTERY"},{0x1f3a7,"HEADPHONES"},{0x1f3a4,"MICROPHONE"},{0x1f4be,"FLOPPY DISK"},{0x1f455,"T-SHIRT"},{0x1f456,"JEANS"},{0x1f45f,"SNEAKER"},{0x1f3a9,"TOP HAT"},{0x1f453,"GLASSES"},{0x1f45c,"HANDBAG"},{0x1f48d,"RING"},{0x1f451,"CROWN"},{0x1f4da,"BOOKS"},{0x270f,"PENCIL"},{0x1f4ce,"PAPERCLIP"},{0x1f4cc,"PUSHPIN"},{0x1f4e6,"PACKAGE"},{0x1f4e9,"ENVELOPE"},{0x1f3a8,"PALETTE"},{0x1f388,"BALLOON"},{0x1f381,"GIFT"},{0x1f514,"BELL"},{0x231b,"HOURGLASS"},{0x1f9ed,"COMPASS"},{0x2693,"ANCHOR"},{0x1f6e1,"SHIELD"},{0x1f48e,"DIAMOND"},{0x1f9f8,"TEDDY BEAR"}};
static_assert(sizeof emoji/sizeof *emoji==99,"emoji count");
static SDL_Texture *styles[20];
extern "C" SDL_Texture *style_texture(int i){return i>=0&&i<20?styles[i]:nullptr;}
static unsigned hashpixels(const std::vector<unsigned>&a){unsigned h=2166136261u;for(auto v:a)h=(h^v)*16777619u;return h;}
static SDL_Texture *upload(SDL_Renderer*r,const std::vector<unsigned>&a){auto t=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,2816,2304);if(t){SDL_UpdateTexture(t,0,a.data(),2816*4);SDL_SetTextureBlendMode(t,SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(t,SDL_ScaleModeLinear);}return t;}
static bool cache(std::vector<unsigned>&a,int style,bool save){char *base=SDL_GetBasePath();std::string dir=std::string(base?base:"")+"CACHE";SDL_free(base);CreateDirectoryA(dir.c_str(),nullptr);std::string path=dir+"/fluent3d-v1-"+std::to_string(style)+".rgba";FILE*f=fopen(path.c_str(),save?"wb":"rb");if(!f)return false;unsigned h=hashpixels(a),got=0;bool ok;if(save)ok=fwrite(&h,4,1,f)==1&&fwrite(a.data(),4,a.size(),f)==a.size();else ok=fread(&got,4,1,f)==1&&fread(a.data(),4,a.size(),f)==a.size()&&fgetc(f)==EOF&&got==hashpixels(a);fclose(f);return ok;}
static unsigned rgba(int r,int g,int b,int a){return (unsigned)r|((unsigned)g<<8)|((unsigned)b<<16)|((unsigned)a<<24);}
// Local alpha-derived depth experiments. RGBA atlas, no external assets.
static SDL_Texture *depthtex[3];
extern "C" SDL_Texture *depth_texture(int mode){return mode>=1&&mode<=3?depthtex[mode-1]:nullptr;}
extern "C" int depth_prepare(SDL_Renderer*r){
 if(depthtex[0]&&depthtex[1]&&depthtex[2])return 1;
 std::vector<unsigned>a(2816*2304),b(a.size());if(!cache(a,0,false))return 0;
 std::vector<float>d(65536),h(65536);
 for(int mode=1;mode<=3;mode++){
 if(depthtex[mode-1])continue;
 for(int id=0;id<99;id++){
 int base=(id/11*256)*2816+id%11*256;
 for(int y=0;y<256;y++)for(int x=0;x<256;x++)d[y*256+x]=(x==0||y==0||x==255||y==255||(a[base+y*2816+x]>>24)<96)?0:512;
 for(int y=1;y<255;y++)for(int x=1;x<255;x++){int k=y*256+x;d[k]=std::min({d[k],d[k-1]+1,d[k-256]+1,d[k-257]+1.414f,d[k-255]+1.414f});}
 for(int y=254;y>0;y--)for(int x=254;x>0;x--){int k=y*256+x;d[k]=std::min({d[k],d[k+1]+1,d[k+256]+1,d[k+257]+1.414f,d[k+255]+1.414f});}
 float mx=*std::max_element(d.begin(),d.end());float radius=mode==1?5:std::max(8.f,mx*(mode==2?.75f:1.f));
 for(int k=0;k<65536;k++){float t=std::min(1.f,d[k]/radius);h[k]=radius*(mode==1?.65f:mode==2?.65f:1.f)*sqrtf(t*(2-t));}
 for(int y=0;y<256;y++)for(int x=0;x<256;x++){int k=y*256+x,i=base+y*2816+x;unsigned v=a[i];if(!(v>>24)){b[i]=0;continue;}float dx=(h[y*256+std::min(255,x+1)]-h[y*256+std::max(0,x-1)])*.5f,dy=(h[std::min(255,y+1)*256+x]-h[std::max(0,y-1)*256+x])*.5f;float nz=1/sqrtf(1+dx*dx+dy*dy);float light=(.42f*dx+.52f*dy+.74f)*nz;float gain=.78f+.30f*light;float spec=mode==3?45*powf(std::max(0.f,(.22f*dx+.28f*dy+.93f)*nz),18):0; b[i]=rgba(std::clamp(int((v&255)*gain+spec),0,255),std::clamp(int(((v>>8)&255)*gain+spec),0,255),std::clamp(int(((v>>16)&255)*gain+spec),0,255),v>>24);}
 }depthtex[mode-1]=upload(r,b);if(!depthtex[mode-1])return 0;
 }return 1;
}
static void variant(const std::vector<unsigned>&src,std::vector<unsigned>&dst,int st){for(int y=0;y<2304;y++)for(int x=0;x<2816;x++){int i=y*2816+x;unsigned v=src[i];int a=v>>24,r=v&255,g=(v>>8)&255,b=(v>>16)&255,l=(r*54+g*183+b*19)/256;int id=y/256*11+x/256;int mx=std::max({r,g,b}),mn=std::min({r,g,b});if(st==1&&mx-mn>35&&l>30&&l<225&&id!=26&&id!=28&&id!=29&&id!=2){int rr=(r*2+g+b)/4,gg=(g*2+b+r)/4,bb=(b*2+r+g)/4;r=(rr+g)/2;g=(gg+b)/2;b=(bb+(v&255))/2;}else if(st==2){r=(r*3+255)/4;g=(g*3+255)/4;b=(b*3+255)/4;}else if(st==3)r=g=b=l;else if(st==4){r=std::min(255,l+30);g=std::min(255,l+9);b=std::max(0,l-24);}else if(st>=5&&st<=7){int edge=0;for(int dy=-2;dy<=2;dy+=2)for(int dx=-2;dx<=2;dx+=2){if(x%256+dx<0||x%256+dx>=256||y%256+dy<0||y%256+dy>=256)continue;unsigned q=src[i+dy*2816+dx];int ql=((q&255)*54+((q>>8)&255)*183+((q>>16)&255)*19)/256;edge=std::max(edge,std::abs(a-int(q>>24)));if(a>100&&(q>>24)>100)edge=std::max(edge,std::abs(l-ql)*3);}a=std::min(255,edge);if(st==5)r=20,g=30,b=32;else if(st==6)r=240,g=235,b=218;else r=90,g=255,b=210;}else if(st==8){r=l>120?235:35;g=l>120?190:75;b=l>120?100:110;}dst[i]=rgba(r,g,b,a);}}
// Experimental treatments preserve the source silhouette and alpha.
static void labvariant(const std::vector<unsigned>&src,std::vector<unsigned>&dst,int st){
 for(int y=0;y<2304;y++)for(int x=0;x<2816;x++){int i=y*2816+x;unsigned v=src[i];int a=v>>24,r=v&255,g=(v>>8)&255,b=(v>>16)&255,l=(r*54+g*183+b*19)/256;int xx=x%256,yy=y%256;int edge=0;
 if(!a){dst[i]=0;continue;}for(int d=-3;d<=3;d+=6){if(xx+d>=0&&xx+d<256)edge=std::max(edge,a-int(src[i+d]>>24));if(yy+d>=0&&yy+d<256)edge=std::max(edge,a-int(src[i+d*2816]>>24));}
 int h=(int)(127+127*sin((xx+yy)*.065));int k=(int)(127+127*sin(l*.065));
 switch(st){case 9:r=std::min(255,r+edge/2);g=std::min(255,g+edge/2);b=std::min(255,b+edge/2);break;
 case 10:r=k;g=std::min(255,k+12);b=std::min(255,k+28);break;
 case 11:r=std::min(255,k+65);g=std::min(255,k+25);b=k/3;break;
 case 12:r=(r+h)/2;g=(g+255-h)/2;b=(b+180)/2;break;
 case 13:if(edge>70)r=g=b=250;break;
 case 14:r=(r+190)/2;g=(g+225)/2;b=(b+255)/2;if(edge>70)r=g=b=245;break;
 case 15:{int t=((xx+yy)%5==0)?-24:8;r=std::clamp(r+t,0,255);g=std::clamp(g+t,0,255);b=std::clamp(b+t,0,255);break;}
 case 16:r=r/64*64+24;g=g/64*64+24;b=b/64*64+24;break;
 case 17:r=(r+g)/2;g=(g+b)/2;b=(b+(int)(v&255))/2;if(edge>70)r=g=b=250;break;
 case 18:r=std::min(255,k+edge/2);g=std::min(255,k+edge/2);b=std::min(255,k+35+edge/2);break;
 case 19:r=(r+255)/2;g=(g+255)/2;b=(b+255)/2;if(edge>70)r=g=b=255;break;}
 dst[i]=rgba(r,g,b,a);}}
extern "C" int lab_prepare(SDL_Renderer*r){std::vector<unsigned>a(2816*2304),b(a.size());if(!cache(a,0,false))return 0;for(int st=9;st<20;st++){if(styles[st])continue;if(!cache(b,st,false)){labvariant(a,b,st);if(!cache(b,st,true))return 0;}styles[st]=upload(r,b);if(!styles[st])return 0;}return 1;}
static bool validate(const std::vector<unsigned>&a){unsigned hashes[99];for(int i=0;i<99;i++){unsigned h=2166136261u;int count=0;for(int y=0;y<256;y++)for(int x=0;x<256;x++){unsigned v=a[(i/11*256+y)*2816+i%11*256+x];if(v>>24){count++;h=(h^v)*16777619u;}}if(count<100){SDL_SetError("Missing emoji: %s",emoji[i].name);return false;}for(int j=0;j<i;j++)if(h==hashes[j]){SDL_SetError("Duplicate emoji: %s / %s",emoji[i].name,emoji[j].name);return false;}hashes[i]=h;}return true;}
extern "C" void scatter_bounds(int,float,float,float,float);
static int ext[99][4];
static void scanbounds(const std::vector<unsigned>&a,bool reset){for(int i=0;i<99;i++){if(reset){ext[i][0]=ext[i][1]=256;ext[i][2]=ext[i][3]=0;}for(int y=0;y<256;y++)for(int x=0;x<256;x++)if(a[(i/11*256+y)*2816+i%11*256+x]>>24){ext[i][0]=std::min(ext[i][0],x);ext[i][1]=std::min(ext[i][1],y);ext[i][2]=std::max(ext[i][2],x+1);ext[i][3]=std::max(ext[i][3],y+1);}scatter_bounds(i,(ext[i][0]-2)/256.f-.5f,(ext[i][1]-2)/256.f-.5f,(ext[i][2]+2)/256.f-.5f,(ext[i][3]+2)/256.f-.5f);}}
#include "board99.h"
static SDL_Texture *board99[20];
extern "C" SDL_Texture *board_texture99(SDL_Renderer*r,int st){
 if(st!=3&&st!=4&&st!=5&&st!=6&&st!=7&&st!=8&&st!=10&&st!=11&&st!=18)return nullptr;
 if(board99[st])return board99[st];
 std::vector<unsigned>a(2816*2304);if(!cache(a,st,false))return nullptr;
 // Expand outline coverage by two source pixels, staying within each tile.
 if(st>=5&&st<=7){auto orig=a;for(int y=0;y<2304;y++)for(int x=0;x<2816;x++){int i=y*2816+x;unsigned v=orig[i];for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){if(x%256+dx<0||x%256+dx>=256||y%256+dy<0||y%256+dy>=256)continue;unsigned q=orig[i+dy*2816+dx];if((q>>24)>(v>>24))v=q;}a[i]=v;}}
 for(auto &v:a)v=board99_pixel(v,st);
 // 128px board tiles, alpha-weighted downsampling prevents dark fringes.
 std::vector<unsigned>b(1408*1152);for(int y=0;y<1152;y++)for(int x=0;x<1408;x++){unsigned aa=0,rr=0,gg=0,bb=0;for(int dy=0;dy<2;dy++)for(int dx=0;dx<2;dx++){unsigned v=a[(y*2+dy)*2816+x*2+dx],al=v>>24;aa+=al;rr+=(v&255)*al;gg+=((v>>8)&255)*al;bb+=((v>>16)&255)*al;}b[y*1408+x]=aa?rgba(rr/aa,gg/aa,bb/aa,aa/4):0;}
 auto t=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,1408,1152);if(t){if(SDL_UpdateTexture(t,nullptr,b.data(),1408*4)){SDL_DestroyTexture(t);return nullptr;}SDL_SetTextureBlendMode(t,SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(t,SDL_ScaleModeLinear);board99[st]=t;}return t;
}
static bool prepare(SDL_Renderer*r,const std::vector<unsigned>&a){scanbounds(a,true);std::vector<unsigned>b(a.size());for(int st=1;st<9;st++){if(!cache(b,st,false)){variant(a,b,st);if(!cache(b,st,true)){SDL_SetError("Cannot save artwork cache");return false;}}scanbounds(b,false);if(!styles[st])styles[st]=upload(r,b);if(!styles[st])return false;}return true;}
extern "C" SDL_Texture *make_pack(SDL_Renderer*r,int pack,int *found){std::vector<unsigned>a(2816*2304);*found=0;active=pack;if(pack==2){char *base=SDL_GetBasePath();std::string path=std::string(base?base:"")+"fluent3d.rgba";SDL_free(base);FILE *f=fopen(path.c_str(),"rb");if(!f){SDL_SetError("Missing fluent3d.rgba");return nullptr;}bool ok=fread(a.data(),4,a.size(),f)==a.size()&&fgetc(f)==EOF;fclose(f);if(!ok||!validate(a)){SDL_SetError("Invalid Fluent 3D atlas");return nullptr;}for(int i=0;i<99;i++){SDL_strlcpy(names[1][i],emoji[i].name,64);SDL_strlcpy(sources[1][i],"MICROSOFT FLUENT 3D",128);ids[1][i]=emoji[i].cp;}*found=99;if(!cache(a,0,true)||!prepare(r,a))return nullptr;return upload(r,a);}SDL_SetError("Legacy Windows artwork disabled");return nullptr;}
extern "C" int save_snapshot_png(SDL_Renderer*r,const char*label,int width,int height){
 if(width<=0||height<=0||width>16384||height>16384)return 0;
 char *base=SDL_GetBasePath(); if(!base)return 0;
 std::string dir=std::string(base)+"SNAPSHOTS";SDL_free(base);
 auto wide=[](const std::string &s){int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);std::wstring w(n,L'\0');if(n)MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,&w[0],n);return w;};
 if(!CreateDirectoryW(wide(dir).c_str(),nullptr)&&GetLastError()!=ERROR_ALREADY_EXISTS)return 0;
 SYSTEMTIME t;GetLocalTime(&t);char suffix[100];snprintf(suffix,sizeof suffix,"_%04u%02u%02u-%02u%02u%02u-%03u.png",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds);
 auto path=wide(dir+"/"+label+suffix);
 std::vector<BYTE> pixels((size_t)width*height*4);
 if(SDL_RenderReadPixels(r,nullptr,SDL_PIXELFORMAT_BGRA32,pixels.data(),width*4)!=0)return 0;
 for(size_t i=3;i<pixels.size();i+=4)pixels[i]=255;
 GdiplusStartupInput input;ULONG_PTR token;if(GdiplusStartup(&token,&input,nullptr)!=Ok)return 0;
 int ok=0;{Bitmap bitmap(width,height,width*4,PixelFormat32bppARGB,pixels.data());CLSID png={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};ok=bitmap.GetLastStatus()==Ok&&bitmap.Save(path.c_str(),&png,nullptr)==Ok;}GdiplusShutdown(token);return ok;
}
// Independent ambient glyphs, deliberately outside the 99 collectible identities.
extern "C" SDL_Texture *ambient_pack(SDL_Renderer*r){
 const unsigned cps[]={0x1f41c,0x1fab2,0x1f577,0x1f40c,0x1f997,0x1f41b,0x1f343,0x1fab6,0x1f980,0x1f41e};
 CoInitializeEx(0,COINIT_APARTMENTTHREADED);ID2D1Factory*df=nullptr;IDWriteFactory*wf=nullptr;IWICImagingFactory*wic=nullptr;IDWriteTextFormat*fmt=nullptr;
 D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&df);DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)&wf);CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic));if(wf)wf->CreateTextFormat(L"Segoe UI Emoji",0,DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,190,L"en-us",&fmt);if(fmt){fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);}
 std::vector<unsigned> atlas(2560*256);for(int i=0;i<10;i++){IWICBitmap*b=nullptr;ID2D1RenderTarget*t=nullptr;ID2D1SolidColorBrush*brush=nullptr;if(df&&wic&&fmt&&SUCCEEDED(wic->CreateBitmap(256,256,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&b))&&SUCCEEDED(df->CreateWicBitmapRenderTarget(b,D2D1::RenderTargetProperties(),&t))&&SUCCEEDED(t->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White),&brush))){unsigned cp=cps[i]-0x10000;wchar_t s[]={wchar_t(0xd800+(cp>>10)),wchar_t(0xdc00+(cp&1023))};t->BeginDraw();t->Clear(D2D1::ColorF(0,0));t->DrawText(s,2,fmt,D2D1::RectF(0,0,256,256),brush,(D2D1_DRAW_TEXT_OPTIONS)4);std::vector<unsigned> p(65536);if(SUCCEEDED(t->EndDraw())&&SUCCEEDED(b->CopyPixels(0,1024,262144,(BYTE*)p.data()))){for(int y=0;y<256;y++)for(int x=0;x<256;x++){unsigned v=p[y*256+x],a=v>>24;if(a)atlas[y*2560+i*256+x]=(a<<24)|(std::min(255u,(v&255)*255/a)<<16)|(std::min(255u,((v>>8)&255)*255/a)<<8)|std::min(255u,((v>>16)&255)*255/a);}}}if(brush)brush->Release();if(t)t->Release();if(b)b->Release();}
 for(int y=0;y<256;y++)for(int x=0;x<256;x++){unsigned &v=atlas[y*2560+x];unsigned l=((v&255)*3+((v>>8)&255)*6+((v>>16)&255))/10;v=(v&0xff000000)|((l/3+8)<<16)|((l/3+12)<<8)|(l/3+18);}if(fmt)fmt->Release();if(wf)wf->Release();if(df)df->Release();if(wic)wic->Release();CoUninitialize();SDL_Texture*t=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,2560,256);if(t){SDL_UpdateTexture(t,nullptr,atlas.data(),10240);SDL_SetTextureBlendMode(t,SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(t,SDL_ScaleModeLinear);}return t;
}
#include "mesh24.h"
extern "C" SDL_Texture *mesh_preview(SDL_Renderer*r,int id,int tilt,int spin,int depth,int slot){static std::vector<unsigned> a;static SDL_Texture*t[2];static int keys[2][4]={{-1,0,0,0},{-1,0,0,0}};if(a.empty()){a.resize(2816*2304);if(!cache(a,0,false)){a.clear();return nullptr;}}if(id<0||id>=99||slot<0||slot>1)return nullptr;if(!t[slot]){t[slot]=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STREAMING,mesh24::W,mesh24::W);if(!t[slot])return nullptr;SDL_SetTextureBlendMode(t[slot],SDL_BLENDMODE_BLEND);SDL_SetTextureScaleMode(t[slot],SDL_ScaleModeLinear);}int k[]={id,tilt,spin,depth};if(memcmp(k,keys[slot],sizeof k)){mesh24::render(a.data()+id/11*256*2816+id%11*256,2816,tilt,spin,depth);if(SDL_UpdateTexture(t[slot],nullptr,mesh24::out,mesh24::W*4)!=0)return nullptr;memcpy(keys[slot],k,sizeof k);}return t[slot];}
