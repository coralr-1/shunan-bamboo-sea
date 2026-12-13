#define TESTING
#include "main.mm"
using namespace walkspace;
void run(P toward,int ticks,float dt,bool fast=true){
 actor.heading=actor.theta=angle(toward);actor.fast=fast;actor.keys[13]=true;
 for(int k=0;k<ticks;k++){
   P last=actor.pos;actor.step(dt);
   for(int sub=1;sub<8;sub++)assert(contact(on(last+(actor.pos-last)*(sub/8.f))).depth<.003f);
   assert(hd(actor.pos,last)<dt*(fast?6.83f:2.86f)+.024f);
   auto h=contact(on(actor.pos));
   if(h.depth>.001f){fprintf(stderr,"overlap %d %.3f\n",h.id,h.depth);abort();}
 }
 actor.keys.reset();actor.fast=false;
}
int main(){@autoreleasepool{
 [NSApplication sharedApplication];startup(1080,1920);
 actor.init();
 for(int i=0;i<29;i++){
   actor.teleport(i);assert(vacant(actor.pos));
   actor.teleport(29);assert(!actor.mode&&vacant(actor.pos)&&actor.byCar());
 }
 fprintf(stderr,"PASS 29 teleports and 29 exits in free space\n");
 actor.init();
 P f=dirAt(0),u=lateral(f),gate=marks[0];fprintf(stderr,"angle gate %.3f opening %.3f\n",angle(f),angle(gateIn()));
 actor.pos=on(gate-f*3.28f);run(u,120,.064);
 float stop=simd_dot(actor.pos-gate,u);fprintf(stderr,"West post %.3f\n",stop);
 assert(stop>3.1&&stop<3.52);
 run(-u,8,.03);assert(simd_dot(actor.pos-gate,u)<stop-1);
 actor.pos=on(gate+u*7.8f-f*2.7f);
 run(norm(u+f*.42),20,.033);
 auto q=actor.pos-gate;
 fprintf(stderr,"Slide along lodge across %.2f forward %.2f\n",simd_dot(q,u),simd_dot(q,f));
 assert(simd_dot(q,u)<9.9&&simd_dot(q,f)>-1.6f);
 actor.pos=on(suv.at-f*4.4f);run(f,42,.064);assert(hd(actor.pos,suv.at)>2.57&&actor.byCar());
 actor.use();assert(actor.mode==4);actor.use();assert(actor.mode==0&&vacant(actor.pos));
 actor.teleport(15);actor.pos=on(marks[15]+lookoutDir*31);run(lateral(lookoutDir),80,.064);
 float side=simd_dot(actor.pos-marks[15],lateral(lookoutDir));
 assert(side>.75&&side<1.01);
 actor.teleport(8);actor.pos=on(marks[8]+Z*13.38);run(-Z,100,.04);
 assert(hd(actor.pos,marks[8]+Z*9.38)>2.97);
 fprintf(stderr,"PASS pillar, release, slide, SUV, glass and bamboo ring\n");
 actor.teleport(7);
 P center=marks[7];int tested=0;
 for(int j=-1;j<=1;++j)for(int i=-1;i<=1;++i){
   int x=int(center.x/16)+i,z=int(center.z/16)+j;
   auto stems=grove(x,z).stems;
   for(auto &s:stems){
    if(s.owner!=-1||s.r<.071f)continue;
    Near n=nearRoad(s.c);
    if(n.dist<3.7f||n.dist>5.6f)continue;
    P dir=norm(s.c-n.q),start=on(n.q);
    if(!vacant(start)||!freeLeg(start,s.c-dir*.62))continue;
    actor.pos=start;
    run(dir,65,.033,false);
    float gap=hd(actor.pos,s.c);
    if(gap>1.3f||gap<.4f)continue;
    float progress=simd_dot(actor.pos-start,dir);
    if(progress>n.dist-.37f)continue;
    if(tested<6)fprintf(stderr,"stem %.5f %.5f dir %.7f %.7f center %.4f %.4f apart %.3f\n",start.x,start.z,dir.x,dir.z,s.c.x,s.c.z,gap);
    actor.pos=start;run(dir,14,.064);
    if(simd_dot(actor.pos-start,dir)>n.dist-.3f)assert(abs(simd_dot(actor.pos-s.c,lateral(dir)))>.37f);
    actor.fly();actor.pos=on(s.c)+Y*4;actor.altitude=4;actor.fly();
    assert(actor.mode==2&&!actor.down);
    actor.pos=on(start)+Y*4;actor.fly();for(int k=0;k<100;k++)actor.step(1./30);assert(actor.mode==0);
    tested++;
   }
 }
 fprintf(stderr,"PASS %d grove approaches, sprint, blocked landing and safe landing\n",tested);assert(tested>0);
 suv.at=O;int points=0;
 for(auto &e:edges)for(float t=0;t<e.L;t+=.065f){
   P p=on(pts[e.a]+e.d*t);Contact hit=contact(p);points++;
   if(hit.depth>.0005f){
     fprintf(stderr,"lane %d blocked id %d depth %.3f\n",int(&e-edges.data()),hit.id,hit.depth);return 1;
   }
 }
 fprintf(stderr,"PASS %d centerline samples on %lu links with %zu fixed collision shapes\n",points,edges.size(),barriers.size());
}}
