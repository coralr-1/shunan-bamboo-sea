#define TESTING
#include "main.mm"
// Isolate the garment with an identity torso and prescribed shoulder motion.
// This checks numerical stability only, not garment fit or real-world textile properties.
int main(){
 P hem[80],previous[80];float peak=0,motion=0;
 for(int k=0;k<485;k++){
   vertices.clear();float clock=k/60.f;
   if(k==480)clock=21; if(k>=481)clock=.1f*(k-480);
   posing=k>300?6:0;
   float gait=k>97&&k<280?1:0;
   auto pose=[&](int joint,P v){
    if(joint==13&&posing)v.y+=.32;
    if(joint==1)v.x+=.013f*gait*sinf(9*clock);
    return v;
   };
   shellCloth([](P p){return p;},pose,clock,gait*clock*2.12f,gait,k==484);
   if(vertices.size()<80*64*6)return 1;
   for(auto &v:vertices)for(int j=0;j<3;j++)
     if(!std::isfinite(v.p[j])||!std::isfinite(v.n[j])||fabs(v.p[j])>2.25f)return 2;
   for(int j=0;j<80;j++){
     P point=vertices[j*6].p;
     if(k==96)hem[j]=point;
     if(k>=98&&k<280){
       peak=max(peak,simd_distance(hem[j],point));
       motion=max(motion,simd_distance(previous[j],point));
     }
     previous[j]=point;
   }
 }
 fprintf(stderr,"485 simulated frames, static to running, raised arm, clock discontinuities and raft. Hem excursion %.2f mm, max frame movement %.2f mm\n",peak*1000,motion*1000);
 if(peak<.01||peak>.09||motion>.08)return 4;
}
