#define TESTING
#include "main.mm"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];startup(864,864);actor.portraitStart();actor.follow();
 vector<unsigned char> data(4*W*H);for(int i=0;i<24;i++){@autoreleasepool{
 for(int j=0;j<2;j++)actor.step(1./60);
 Shot s=actor.camera();P v=facing(actor.heading);
 s.eye=s.man+Y*1.12+lateral(v)*(i<12?2.36:-1.84)-v*(i<12?.16:1.55);
 s.target=s.man+Y*1.028;
 s.phase=(i%12)/12.f;s.speed=1;
 render(s,actor.clock);
 [output getBytes:data.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
 fwrite(data.data(),1,data.size(),stdout);
 }}
}}
