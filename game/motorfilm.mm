#define TESTING
#include "main.mm"
// One continuous take, with the normal start, inputs, camera and driver assistance.
int main(int argc,char **argv){@autoreleasepool{
 bool film=argc>1;
 [NSApplication sharedApplication];startup(960,540);actor.init();
 auto g=[[Game alloc]initWithFrame:NSMakeRect(0,0,1280,720) device:dev];
 auto key=[&](int k,bool down){
   auto e=[NSEvent keyEventWithType:down?NSEventTypeKeyDown:NSEventTypeKeyUp location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"" charactersIgnoringModifiers:@"" isARepeat:NO keyCode:k];
   if(down)[g keyDown:e];else [g keyUp:e];
 };
 auto press=[&](int k){key(k,true);key(k,false);};
 if(film){
  movie.width=2560;movie.height=1440;
  if(!movie.start([NSString stringWithUTF8String:argv[1]],0))return 1;
 }
 for(int k=0;k<720;k++){@autoreleasepool{
   if(k==21)key(13,true);
   if(k==78)key(13,false);
   if(k==86){press(14);assert(actor.mode==4);}
   if(k==116)key(13,true);
   if(k==230){key(13,false);press(7);assert(actor.automatic);}
   if(k==573)key(49,true);
   if(k==622){key(49,false);press(14);assert(!actor.mode);}
   if(k==653)key(13,true);
   if(k==707)key(13,false);
   int before=int(actor.phase*2);
   P old=actor.pos;actor.step(1./30);
   assert(hd(actor.pos,old)<.51);
   auto shot=actor.camera();
   if(film){
     fprintf(stdout,"%d %d %.5f %d\n",k,actor.mode,suv.vel,int(actor.phase*2)!=before);
     movie.tick(shot,actor.clock,k);
   }else if(k%30==0){
     render(shot,actor.clock);
     vector<unsigned char>b(4*W*H);[output getBytes:b.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
     fwrite(b.data(),1,b.size(),stdout);
   }
 }}
 if(film){movie.finish(false);movie.wait();if(movie.frame!=719||movie.writer.status!=AVAssetWriterStatusCompleted)return 7;}
 fprintf(stderr,"West gate, %.1f m, 720 frames, on foot at end, no cuts\n",suv.trip);
}}
