#define TESTING
#include "main.mm"
// Use the same input-controlled follower both for the approach and the recorded walk.
int main(int argc,char **argv){@autoreleasepool{
 bool film=argc>1;
 [NSApplication sharedApplication];startup(540,960);actor.init();
 auto go=[&](int i,float until){
   actor.keys[7]=true;actor.selectGoal(i);actor.follow();
   int t=0;while(actor.automatic&&actor.route.left>until&&t++<25000)actor.step(1./30);
   actor.keys.reset();assert(t<25000);
 };
 go(9,0);assert(hd(actor.pos,marks[9])<.4);
 go(10,83.5);assert(actor.route.left>80&&actor.automatic);
 actor.zoom=.763;actor.pitch=.088f;actor.theta=actor.heading;
 fprintf(stderr,"Cliff trail to Tianbao, %.2f m remain\n",actor.route.left);
 if(film){
  movie.width=1440;movie.height=2560;
  if(!movie.start([NSString stringWithUTF8String:argv[1]],0))return 1;
 }
 int arrived=0;
 for(int k=0;k<570;k++){@autoreleasepool{
   int before=int(actor.phase*2);
   P old=actor.pos;actor.step(1./30);
   assert(hd(actor.pos,old)<.173);
   if(actor.automatic){
     float f=smooth((13-actor.route.left)/13);
     actor.theta=orient(actor.heading,angle(fortAxis)+.062f,f);
     actor.pitch=.104-.306*f;
     actor.zoom=.775+.094*cosf(k*.011);
     actor.wait=.28;
   }else{
     if(!arrived)arrived=k;
     actor.theta=orient(actor.theta,angle(fortAxis)+.062,.083);
     actor.heading=orient(actor.heading,angle(fortAxis),.16);
     actor.pitch=mix(actor.pitch,-.191f,.036f);
   }
   auto shot=actor.camera();
   if(film){
     if(int(actor.phase*2)!=before)fprintf(stdout,"%d\n",k);
     movie.tick(shot,actor.clock,k);
   }else if(k%30==0){
     render(shot,actor.clock);
     vector<unsigned char>b(4*W*H);[output getBytes:b.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
     fwrite(b.data(),1,b.size(),stdout);
   }
 }}
 if(film){movie.finish(false);movie.wait();if(movie.frame!=569||movie.writer.status!=AVAssetWriterStatusCompleted)return 7;}
 assert(hd(actor.pos,marks[10])<.4&&arrived);
 fprintf(stderr,"Arrival frame %d; 570 total, no cuts\n",arrived);
}}
