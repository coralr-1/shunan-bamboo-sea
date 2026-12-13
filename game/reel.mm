#define TESTING
#include "main.mm"
// This drives the same inputs as the live game. No destination change or camera cuts.
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);actor.portraitStart();
 bool board=getenv("DECK")!=nullptr;
 if(board){
   actor.selectGoal(8);actor.keys[7]=true;actor.follow();
   while(actor.automatic)actor.step(1./30);
   actor.keys.reset();actor.use();actor.wait=0;actor.pitch=.115;
   actor.theta=actor.heading=angle(actor.route.look(actor.pos,5)-actor.pos);
 }
 const bool video=argc>1;
 if(video){movie.width=board?2560:1440;movie.height=board?1440:2560;}
 if(video&&!movie.start([NSString stringWithUTF8String:argv[1]],0))return 1;
 int air=-1,frames=0;
 if(!board)actor.follow();
 for(int k=0;k<1100;k++){@autoreleasepool{
  if(board&&k==535){fprintf(stderr,"Lift at %.1f m remaining\n",actor.route.left);assert(actor.route.left>1460&&actor.route.left<1530);air=k;actor.fly();}
  if(!actor.automatic&&air<0){air=k;actor.fly();}
  int t=k-air;
  if(board){
   if(air<0){
    actor.fast=k>63&&actor.route.left>1552;
    if(k>210)actor.zoom=mix(actor.zoom,1.29,.033);
   }else{
    actor.keys[14]=t<110;actor.keys[1]=t>=20&&t<106;
    actor.keys[2]=t>=106&&t<231;
    actor.fast=false;
    P goal=actor.departure+(marks[8]-actor.departure)*(.20*smooth(t/190.f));
    P g=goal-(actor.pos+Y*1.6);
    actor.theta=orient(actor.theta,angle(g),.099*smooth(t/50.f));
    actor.pitch=mix(actor.pitch,.13+1.24*smooth(t/115.f),.13);
    if(t>244)break;
   }
  }else if(air<0){
   actor.fast=k>=171&&actor.route.left>34;
   // let the camera gradually rise to show the roof at the end of the walk
   if(actor.route.left<28){
    P a=towerBase-actor.pos;float u=smooth((28-actor.route.left)/26);
    actor.theta=orient(actor.theta,angle(a),.128*u);
    actor.pitch=mix(actor.pitch,.117f-.397f*u,.095);
    actor.wait=.28;
   }
  }else{
   actor.keys[14]=t<85;
   actor.keys[1]=t>=25&&t<71;
   actor.keys[2]=t>=71&&t<181;
   actor.fast=false;
   P g=towerBase+Y*14-(actor.pos+Y*1.64);
   actor.theta=orient(actor.theta,angle(g),.18);
   actor.pitch=mix(actor.pitch,-atan2f(g.y,len(g)),.152);
   if(t>197)break;
  }
  int previous=int(actor.phase*2);
  actor.step(1./30);
  if(!board&&k<148){
    // One uninterrupted shoulder orbit within the path width.
    float u=smooth(k/147.f);
    float v=.5f-.5f*cosf(tau*k/147.f);
    actor.theta=actor.heading-.87f*v;
    actor.zoom=.77f+.23f*u-.125f*v;
    actor.pitch=.076+.06*u-.098*v;
  }
  Shot s=actor.camera();frames++;
  if(video&&int(actor.phase*2)!=previous&&actor.mode==0)fprintf(stdout,"%d\n",k);
  if(video)movie.tick(s,actor.clock,k);
  else if(k%30==0||k-air==197&&air>=0){
   if(getenv("PORTRAIT")){
     if(W!=1080){
      W=1080;H=1920;color=makeTex(W,H,HDR);depth=makeTex(W,H,DEP);refl=makeTex(W/2,H/2,HDR);reflDepth=makeTex(W/2,H/2,DEP);output=makeTex(W,H,OUT,true);
     }
   }
   render(s,actor.clock);
   vector<unsigned char> data(4*W*H);[output getBytes:data.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
   fwrite(data.data(),1,data.size(),stdout);
  }
 }}
 if(video){movie.finish(false);movie.wait();if(movie.frame!=frames-1||movie.writer.status!=AVAssetWriterStatusCompleted)return 7;}
 fprintf(stderr,"first flight %d frames total %d final offset %.3f\n",air,frames,hd(actor.pos,towerBase));
}}
