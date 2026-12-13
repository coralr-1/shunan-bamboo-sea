#define TESTING
#include "main.mm"
// Portrait dolly at the gate. Advance the same controller along the real in-game network first.
int main(int argc,char **argv){@autoreleasepool{
 const bool proof=argc==1;
 [NSApplication sharedApplication];startup(proof?540:2160,proof?960:3840);actor.init();
 actor.selectGoal(13);actor.keys[7]=true;actor.follow();int count=0;
 while(actor.automatic&&count++<20000)actor.step(1./30);
 actor.keys.reset();if(hd(actor.pos,marks[13])>.4)return 10;
 studio.start();studio.ev=0;studio.lens=0;studio.blur=0;sunlight=0;
 posing=7;lookLens=true;smileLevel=2;
 float origin=angle(templeAxis);studio.yaw=PI-origin-.326;
 vector<unsigned char>b(4*W*H);
 for(int i=0;i<360;i+=proof?59:1){@autoreleasepool{
  float u=i/359.f,f=.22f*u+.78f*smooth(u);
  studio.angle=origin+.218f-.134f*f;
  studio.pan=-.054f*f;
  studio.d=9.81f-8.08f*f;
  studio.tilt=-.184f+.068f*f;
  studio.height=2.55f-1.22f*f;
  actor.clock=5+i/30.f;
  auto s=studio.camera();s.blur=.93f*smooth((f-.52f)/.46f);
  render(s,actor.clock);
  [output getBytes:b.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
  if(fwrite(b.data(),1,b.size(),stdout)!=b.size())return 9;
 }}
}}
