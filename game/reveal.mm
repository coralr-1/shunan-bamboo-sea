#define TESTING
#include "main.mm"
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1080,1920);actor.init();actor.teleport(17);
 studio.start();smileLevel=1;studio.reveal();
 bool film=argc>1;
 if(film&&!movie.start([NSString stringWithUTF8String:argv[1]],0))return 1;
 P stand=actor.pos;
 for(int k=0;k<240;k+=film?1:59){@autoreleasepool{
    float time=k/30.f;
    studio.elapsed=time;studio.frameAt(time/8.f);actor.clock=1.63f+time;
    Shot s=studio.camera();assert(hd(stand,s.man)<.001f);
    if(film)movie.tick(s,actor.clock,k);
    else{render(s,actor.clock);vector<unsigned char>b(4*W*H);[output getBytes:b.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];fwrite(b.data(),1,b.size(),stdout);}
 }}
 if(film){
  movie.finish(false);movie.wait();if(movie.frame!=239||movie.writer.status!=AVAssetWriterStatusCompleted)return 7;
  fprintf(stderr,"PASS waterfall R, 240 frames in one shot, same subject position\n");
 }
}}
