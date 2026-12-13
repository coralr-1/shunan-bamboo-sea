#import <Cocoa/Cocoa.h>
#import <MetalKit/MetalKit.h>
#import <AVFoundation/AVFoundation.h>
#include <unordered_map>
#include <map>
#include <queue>
#include <bitset>
#include "mesh.h"
#include "traveller.h"
#include "walker.h"
struct Shot{P eye,target,man,departure=O;float leaveYaw=0;float fov=53,speed=0,phase=0,yaw=0;int mode=0;bool hideBody=false;float blur=0,exposure=0;};
struct U{P eye,f,r,h,sun,sc,sx,sy,man;F opts;F other;F view;F focus;};
using Tex=id<MTLTexture>;using Buf=id<MTLBuffer>;using Pipe=id<MTLRenderPipelineState>;
id<MTLDevice> dev;id<MTLCommandQueue> commandQ;id<MTLLibrary> lib;
id<MTLDepthStencilState> test;
Tex mirrorImage,mirrorDepth,innerLight,outerLight,shore,atlas[34],color,depth,refl,reflDepth,shadowMap,output;
Pipe base,shade,sky,post;Buf placeholder;int W,H;
const auto HDR=MTLPixelFormatRGBA16Float,DEP=MTLPixelFormatDepth32Float,OUT=MTLPixelFormatBGRA8Unorm;
Tex makeTex(int w,int h,MTLPixelFormat fmt,bool cpu=false){
 auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:NO];
 desc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
 desc.storageMode=cpu?MTLStorageModeShared:MTLStorageModePrivate;return [dev newTextureWithDescriptor:desc];
}
Pipe pipeline(NSString *v,NSString *f,MTLPixelFormat fmt,bool dep=true){
 auto desc=[MTLRenderPipelineDescriptor new];desc.vertexFunction=[lib newFunctionWithName:v];desc.fragmentFunction=[lib newFunctionWithName:f];
 desc.colorAttachments[0].pixelFormat=fmt;if(dep)desc.depthAttachmentPixelFormat=DEP;
 NSError *err=nil;auto p=[dev newRenderPipelineStateWithDescriptor:desc error:&err];if(!p){NSLog(@"%@",err);exit(1);}return p;
}
Buf upload(){return [dev newBufferWithBytes:vertices.data() length:vertices.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];}
void resizeFrame(int w,int h){
 W=w;H=h;
 color=makeTex(W,H,HDR);depth=makeTex(W,H,DEP);refl=makeTex(W/2,H/2,HDR);reflDepth=makeTex(W/2,H/2,DEP);
 output=makeTex(W,H,OUT,true);
}
void setup(int w,int h,bool live){
 dev=MTLCreateSystemDefaultDevice();commandQ=[dev newCommandQueue];W=w;H=h;
 NSError *err=nil;NSString *src=[NSString stringWithContentsOfFile:@"forest.metal" encoding:NSUTF8StringEncoding error:&err];
 lib=[dev newLibraryWithSource:src options:nil error:&err];if(!lib){NSLog(@"%@",err);exit(1);}
 base=pipeline(@"world",@"paint",HDR);shade=pipeline(@"shadow",@"shadeDepth",MTLPixelFormatInvalid);sky=pipeline(@"screen",@"background",HDR);post=pipeline(@"screen",@"grade",OUT,false);
 auto st=[MTLDepthStencilDescriptor new];st.depthCompareFunction=MTLCompareFunctionLess;st.depthWriteEnabled=YES;test=[dev newDepthStencilStateWithDescriptor:st];
 auto loader=[[MTKTextureLoader alloc]initWithDevice:dev];
 int i=0;
 for(NSString *n in @[@"bough.png",@"crown.png",@"red_sandstone_pavementDiffuse.jpg",@"red_sandstone_pavementnor_gl.jpg",@"forest_ground_04Diffuse.jpg",@"sat.png",
 @"rough_linen_Diffuse.jpg",@"rough_linen_nor_gl.jpg",@"worn_asphalt_Diffuse.jpg",@"worn_asphalt_nor_gl.jpg",@"rock_pitted_mossy_Diffuse.jpg",@"rock_pitted_mossy_nor_gl.jpg",@"rock_face_03_Diffuse.jpg",@"rock_face_03_nor_gl.jpg",@"brown_mud_leaves_01_Diffuse.jpg",@"brown_mud_leaves_01_nor_gl.jpg",@"bamboo_wall_Diffuse.jpg",@"bamboo_wall_nor_gl.jpg",@"sky.png",@"grey_roof_tiles_Diffuse.jpg",@"grey_roof_tiles_nor_gl.jpg",@"grey_plaster_02_Diffuse.jpg",@"grey_plaster_02_nor_gl.jpg",@"weathered_brown_planks_Diffuse.jpg",@"weathered_brown_planks_nor_gl.jpg",@"trekker_albedo.jpg",@"trekker_rough.jpg",@"trekker_normal.jpg",@"ruck_albedo.jpg",@"ruck_rough.jpg",@"ruck_normal.jpg",@"faceA.jpg",@"faceR.jpg",@"faceN.jpg"]){
 auto url=[NSURL fileURLWithPath:[@"assets/" stringByAppendingString:n]];
 atlas[i]=[loader newTextureWithContentsOfURL:url options:@{MTKTextureLoaderOptionSRGB:@NO,MTKTextureLoaderOptionGenerateMipmaps:@YES} error:&err];if(!atlas[i++]){NSLog(@"%@ %@",n,err);exit(1);}
 }
 mirrorImage=makeTex(448,136,HDR);mirrorDepth=makeTex(448,136,DEP);
 resizeFrame(w,h);
 int size=live?3072:4096;shadowMap=makeTex(size,size,DEP);
}
auto pass(id<MTLCommandBuffer> cb,Tex tex,Tex dep){
 auto pd=[MTLRenderPassDescriptor renderPassDescriptor];
 if(tex){auto a=pd.colorAttachments[0];a.texture=tex;a.loadAction=MTLLoadActionDontCare;a.storeAction=MTLStoreActionStore;}
 if(dep){auto a=pd.depthAttachment;a.texture=dep;a.loadAction=MTLLoadActionClear;a.storeAction=MTLStoreActionStore;a.clearDepth=1.;}
 auto enc=[cb renderCommandEncoderWithDescriptor:pd];if(dep)[enc setDepthStencilState:test];return enc;
}
#include "map.h"
#include "collision.h"
#include "scenery.h"
#include "terrain.h"
bool dry(P);
#include "motor.h"
#include "suv.h"
float ridePosition=-1;
int sunlight=0;
void startup(int w=1920,int h=1080){
 setup(w,h,true);initializeMap();
 auto horizon=[](const char* path,int w,int h){
   Tex tx=makeTex(w,h,MTLPixelFormatRGBA8Unorm,true);
   vector<uint32_t> b(w*h);FILE *f=fopen(path,"rb");
   if(!f||fread(b.data(),4,w*h,f)!=w*h)abort();fclose(f);
   [tx replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 withBytes:b.data() bytesPerRow:w*4];return tx;
 };
 innerLight=horizon("assets/terrainLight.bin",1590,1040);
 outerLight=horizon("assets/mountainsLight.bin",751,663);
 shore=makeTex(1590,1040,MTLPixelFormatR32Float,true);
 [shore replaceRegion:MTLRegionMake2D(0,0,1590,1040) mipmapLevel:0 withBytes:wet bytesPerRow:1590*4];architectureSetup();distantHills();
}
void render(Shot s,float t,id<CAMetalDrawable> draw=nil){
 portraitEye=s.eye;surroundings(s);
 float alt=s.eye.y-elev(s.eye),dWater=coast(s.eye);
 float level=waterY(s.eye,85);
 if(level<0)level=waterY(s.man,95);
 bool reflect=level>0&&dWater<104&&alt<108;
 int j=reflect?1:alt>17||s.mode==3?2:0;
 U u={};u.eye=s.eye;u.f=unit(s.target-s.eye);float f=1/tanf(PI*s.fov/360);
 u.r=unit(cross3(u.f,Y))*f*(float(H)/W);u.h=unit(cross3(u.r,u.f))*f;
 u.focus=F{simd_dot(s.man+Y*1.36-u.eye,u.f),s.blur,s.exposure,0};u.man=s.man;u.view=F{smooth((alt-4.f)/26.f),alt,float(sunlight==3),float(s.mode)};
 u.sun=unit(sunlight==1?P{-.61,.31,-.68}:sunlight==2?P{.49,.89,.41}:P{.33,.58,-.71});
 float span=j==2?71:j==1?37:25;
 u.sc=s.man+Y*4+u.f*6;
 u.sx=unit(cross3(Y,u.sun))/span;u.sy=unit(cross3(u.sun,u.sx))/span;
 u.opts=F{t,float(j),float(W),float(H)};
 u.other=F{s.yaw,reflect?level:-10000.f,0,s.mode==1?1.f:0.f};
 vertices.clear();
 const bool rearView=s.mode==4&&s.hideBody;
 if(s.mode==1){
  raft(O,t);
  for(auto &v:vertices){
   auto rot=[&](P v){return X*(v.x*cos(s.yaw)+v.z*sin(s.yaw))+Y*v.y+Z*(v.z*cos(s.yaw)-v.x*sin(s.yaw));};
   v.p=rot(v.p)+s.man-Y*.074;v.n=rot(v.n);
  }
  if(!s.hideBody)hero(s.man-Y*.012,0,0,t,true,s.yaw);
 }else if(s.mode==0&&!s.hideBody)hero(s.man,s.phase,s.speed,t,false,s.yaw);
 if(s.mode==2&&simd_distance(s.eye,s.departure)>1.44&&simd_distance(s.eye,s.departure)<116)hero(s.departure,0,0,t,false,s.leaveYaw);
 if(hd(s.eye,suv.at)<185)drawSUV(rearView);
 if(s.mode!=1)for(P p:moored)if(hd(s.eye,p)<365)raft(p,t);
 if(hd(s.eye,(lower+upper)*.5)<1800){
  float a=ridePosition<0?fmodf(t*.004,1):ridePosition;
  for(int side:{-1,1})for(int k=-10;k<=10;k++){
   float b=(side>0?a:1.f-a)+k*.112;
   if(b>=0&&b<=1&&hd(rope(b,side),s.eye)<667)cabin(rope(b,side),t,k%3==0);
  }
 }
 if(alt<20){
  rng.seed(27);
  for(int i=0;i<78;i++){
   float y=R(0,12)-t*R(.31,1.02);y-=12*floor(y/12);
   P a={R(-14,14)+sin(t*1.4+i)*.76,y-.4f,R(-14,14)+sin(t*.72+i)*.88};
   a+=s.man;leaf(a,a+dir(i+t)*R(.066,.146)+Y*(.04*sin(t*5+i)),.012,C(i%3==0?0xd4ac36:0x9cad44),4);
  }
 }else{
  int k=vertices.size();birds(26+fmodf(t,14));translate(k,marks[6]);
 }
 if(!vertices.empty())batches.push_back(freeze(s.man,330));
 auto cb=[commandQ commandBuffer];
 // Render the mirror independently of water reflections. The mirrored camera
 // stays aligned to the car as the player looks around the cockpit.
 for(int k:{0,1,3,2}){
  if(k==3&&!rearView)continue;
  if(k==1&&!reflect)continue;
  bool mir=k==1;U p=u;
  if(mir){p.eye.y=2*level-p.eye.y;p.f.y*=-1;p.r.y*=-1;p.h.y*=-1;p.h*=-1;p.opts.z*=.5;p.opts.w*=.5;p.other.z=1;}
  if(k==3){
    P along=roadForward();
    p.eye=suv.at+Y*1.52-along*2.15;
    p.f=unit(-along-Y*.062);
    p.r=unit(cross3(p.f,Y))*1.18;
    p.h=unit(cross3(p.r,p.f))*3.88;
    p.opts.z=448;p.opts.w=136;
  }
  auto e=pass(cb,k==0?nil:k==3?mirrorImage:mir?refl:color,k==0?shadowMap:k==3?mirrorDepth:mir?reflDepth:depth);
  [e setVertexBytes:&p length:sizeof(p) atIndex:1];[e setFragmentBytes:&p length:sizeof(p) atIndex:1];
  for(int q=0;q<5;q++)[e setFragmentTexture:atlas[q] atIndex:q];
  if(k){
   for(int q=6;q<34;q++)[e setFragmentTexture:atlas[q] atIndex:q+(q>=31?6:4)];
   [e setRenderPipelineState:sky];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
   [e setFragmentTexture:k==2&&rearView?mirrorImage:atlas[0] atIndex:40];
   [e setFragmentTexture:shadowMap atIndex:5];[e setFragmentTexture:mir?atlas[0]:refl atIndex:6];[e setFragmentTexture:atlas[5] atIndex:7];[e setFragmentTexture:shore atIndex:8];[e setFragmentTexture:inscriptions atIndex:9];[e setFragmentTexture:innerLight atIndex:35];[e setFragmentTexture:outerLight atIndex:36];
  }else [e setDepthBias:.00002 slopeScale:1.55 clamp:.00068];
  [e setRenderPipelineState:k?base:shade];
  // Reject entire tiles outside this pass, especially forward scenery in
  // the rear mirror and the inverse. The main and mirror frusta differ.
  float rx=sqrtf(1+simd_length_squared(p.r)),ry=sqrtf(1+simd_length_squared(p.h));
  for(auto &m:batches){
   if(!k){
     if(m.background||!m.size||hd(m.center,u.sc)>m.size+span*2.35)continue;
     P d=m.center-u.sc;
     if(abs(simd_dot(d,u.sx))*span>m.size+span+2||abs(simd_dot(d,u.sy))*span>m.size+span+2)continue;
   }else if(m.size>0){
     P d=m.center-p.eye;float z=simd_dot(d,p.f),size=m.size+(m.background?0.f:3.f);
     if(z< -size||abs(simd_dot(d,p.r))>z+size*rx||abs(simd_dot(d,p.h))>z+size*ry)continue;
   }
   [e setVertexBuffer:m.buf offset:0 atIndex:0];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:m.count];
  }
  [e endEncoding];
 }
 auto e=pass(cb,draw?draw.texture:output,nil);[e setRenderPipelineState:post];
 [e setFragmentBytes:&u length:sizeof(u) atIndex:1];[e setFragmentTexture:color atIndex:0];[e setFragmentTexture:depth atIndex:1];[e setFragmentTexture:shadowMap atIndex:5];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[e endEncoding];
 if(draw)[cb presentDrawable:draw];[cb commit];[cb waitUntilCompleted];if(cb.error){NSLog(@"%@",cb.error);exit(1);}
}
#include "player.h"
#include "recorder.h"
#include "live.h"
#ifndef TESTING
int main(){@autoreleasepool{return play();}}
#endif
