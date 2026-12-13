#define TESTING
#include "main.mm"
// Measure synchronised 1080p renderer timings only, without HUD or display pacing.
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);
 bool lite=argc>1&&atoi(argv[1])==720;
 if(lite)resizeFrame(1280,720);
 for(int pass=0;pass<1;pass++)for(int k=0;k<4;k++){@autoreleasepool{
   actor=Player{};actor.init();posing=0;
   if(k==1||k==2){
    actor.keys[13]=true;for(int j=0;j<57;++j)actor.step(1./30);actor.use();
    actor.keys[13]=true;for(int j=0;j<230;++j)actor.step(1./30);
    actor.keys.reset();actor.drive();actor.first=k==2;
   }
   if(k==3){actor.teleport(17);studio.start();studio.yaw=PI-studio.angle;lookLens=true;}
   vector<float> ticks;float worst=0,load=0;int verts=0;
   for(int i=0;i<60;i++){@autoreleasepool{
    double t=CACurrentMediaTime();
    if(posing)studio.tick(1./30);else actor.step(1./30);
    render(posing?studio.camera():actor.camera(),actor.clock);
    float ms=(CACurrentMediaTime()-t)*1000;
    if(i==0){load=ms;for(auto &m:batches)verts+=m.count;}
    if(i>=16)ticks.push_back(ms);
   }}
   sort(ticks.begin(),ticks.end());
   printf("%d %-10s first %.2f median %.2f p95 %.2f max %.2f ms vertices %d\n",pass,k==0?"west":k==1?"driving":k==2?"cockpit":"portrait",load,ticks[21],ticks[41],ticks.back(),verts);fflush(stdout);
   if(posing)studio.stop();
 }}
}}
