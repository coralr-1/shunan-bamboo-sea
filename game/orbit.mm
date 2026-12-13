#define TESTING
#include "main.mm"
// One continuous camera move, same world position, lens and gesture.
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1080,1920);actor.portraitStart();actor.follow();
 for(int i=0;i<78;i++)actor.step(1./30);
 studio.start();studio.ev=-1;smileLevel=1;studio.yaw=-studio.angle;
 studio.beginOrbit();
 const bool film=argc>1;
 if(film){
  movie.width=1440;movie.height=2560;
  if(!movie.start([NSString stringWithUTF8String:argv[1]],0))return 1;
 }
 for(int i=0;i<360;i+=film?1:24){@autoreleasepool{
  studio.frameAt(i/359.f);
  actor.clock=2.6+i/30.f;
  auto s=studio.camera();
  if(film)movie.tick(s,actor.clock,i);
  else{
   render(s,actor.clock);
   vector<unsigned char>b(4*W*H);[output getBytes:b.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
   fwrite(b.data(),1,b.size(),stdout);
  }
 }}
 if(film){movie.finish(false);movie.wait();if(movie.frame!=359||movie.writer.status!=AVAssetWriterStatusCompleted)return 7;}
}}
