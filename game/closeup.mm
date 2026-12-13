#define TESTING
#include "main.mm"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];startup(864,960);actor.portraitStart();studio.start();actor.clock=.75;
 vector<unsigned char> data(4*W*H);
 for(int i=0;i<12;i++){@autoreleasepool{
   posing=(int[]){1,2,3,7,6,6,4,8,7,1,1,6}[i];lookLens=i==3||i==7||i==8||i==10;
   smileLevel=i%3;studio.d=i<4?1.39f:i==8||i==10?1.01f:i==9?3.77f:2.16f;studio.height=i<4||i==8||i==10?1.576f:i==9?1.036:1.393f;
   studio.tilt=0;studio.blur=1;studio.lens=1;studio.ev=0;
   studio.yaw=PI-studio.angle-(float[]){0,.77,.71,.13,.396,1.49,.62,.55,.31,.16,0,-.8}[i];
   auto s=studio.camera();render(s,actor.clock);
   [output getBytes:data.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
   fwrite(data.data(),1,data.size(),stdout);
 }}
}}
