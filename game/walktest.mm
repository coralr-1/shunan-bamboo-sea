#define TESTING
#include "main.mm"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];startup(1280,720);
 int done=0;float biggest=0,worst=0;P where=O;
 for(int k=0;k<marks.size();k++){
 for(int i=0;i<marks.size();i++)if(i!=k){@autoreleasepool{
   Player a;a.pos=marks[k];a.selectGoal(i);
   if(hd(a.pos,marks[k])>0)return 5;
   if(k<i)printf("%s,%s,%.4f,%.4f,%.4f\n",title(k).UTF8String,title(i).UTF8String,mapDistance(a.pos,marks[i]),a.route.left,a.route.est);
   a.keys[7]=true;a.follow();int f=0;
   while(a.automatic&&++f<10000){
    P p=a.pos;a.step(.05);float d=hd(p,a.pos);
    biggest=max(biggest,d);
    float h=abs(elev(a.pos)-a.pos.y);if(h>worst){where=a.pos;worst=h;}
   }
   if(hd(a.pos,marks[i])>.4||f>=10000||biggest>3.76){fprintf(stderr,"ERROR %d -> %d %d %.3f %.3f\n",k,i,f,hd(a.pos,marks[i]),biggest);return 3;}
   done++;
 }}
 }
 fprintf(stderr,"%d pairs OK. Largest step %.4f of 3.75m. Ground diff %.3f at %.1f,%.1f\n",done,biggest,worst,where.x,where.z);
 if(worst>.05f)return 32;
 for(int i:{5,22,12,11,18}){
   Player a;a.pos=marks[i];a.fast=true;a.use();int f=0;
   while(a.stage&&++f<500)a.step(.03);if(!a.mode)return 7;
   int dest=i==5?22:i==22?5:i;
   if(a.mode==1){
    a.keys[13]=true;
    for(int k=0;k<120;k++)a.step(.03);
    fprintf(stderr,"%d raft outbound %.1f m\n",i,hd(a.pos,a.pier()));a.keys.reset();a.use();
   }
   while((a.mode||a.stage)&&++f<4000)a.step(.03);
   fprintf(stderr,"station %d -> %d in %d ticks, err %.2f\n",i,dest,f,hd(a.pos,marks[dest]));
   if(hd(a.pos,marks[dest])>.12)return 8;
 }
 {
   Player a;a.pos=marks[8];a.use();float len=a.route.left,dist=0;
   if(!a.loopTour||len<1690||len>1710)return 13;
   a.keys[7]=true;
   for(int k=0;k<720&&a.automatic;k++){
    P old=a.pos;a.step(.05);dist+=hd(old,a.pos);if(hd(old,a.pos)>3.76)return 14;
    if(k==48){a.follow();P v=a.pos;a.step(.05);if(hd(v,a.pos)>.01)return 15;a.follow();}
   }
   if(a.automatic||hd(a.pos,marks[8])>.5||abs(len-dist)>22)return 16;
   fprintf(stderr,"Bamboo loop %.2f m, integrated motion %.2f m, pause/resume OK\n",len,dist);
   for(int j=0;j<=143;j++){P p=marks[8]+Z*9.38+dir(j*tau/144)*4;if(abs(elev(p)-marks[8].y)>.02)return 17;}
 }
 {
  Player a;a.init();P start=a.pos;a.tour();a.keys[7]=true;
  if(hd(start,a.pos)>.001)return 18;
  bitset<21> reached;int k=0;
  float L=0;
  while(a.touring()&&k++<33000){
   if(k==21||k==317){P before=a.pos;a.follow();for(int j=0;j<30;j++)a.step(.05);if(!a.tourPaused||hd(a.pos,before)>.001)return 19;a.follow();}
   P old=a.pos;a.step(.05);if(hd(old,a.pos)>3.76)return 20;
   for(int i=0;i<21;i++)if(hd(a.pos,marks[i])<.31)reached[i]=true;
   L+=mapDistance(old,a.pos);
  }
  if(a.touring()||reached.count()!=21||a.visited!=21)return 22;
  fprintf(stderr,"Continuous sightseeing %zu/21, %.1f m, %d ticks, pauses OK\n",reached.count(),L,k);
  a.tour();a.step(.05);a.keys[13]=true;a.step(.05);if(a.touring()||a.automatic)return 23;
 }
 {
   Player a;a.pos=marks[15];a.theta=angle(lookoutDir);a.keys[13]=true;
   for(int j=0;j<575;j++)a.step(1./30);
   if(!onLookout(a.pos)||hd(a.pos,marks[15])<39.5)return 24;
   a.keys.reset();a.selectGoal(16);a.follow();a.keys[7]=true;
   int t=0;while(a.automatic&&++t<3500)a.step(.033);
   if(hd(a.pos,marks[16])>.35)return 25;
   a.pos=marks[8]+Z*13.38;a.selectGoal(8);a.follow();a.keys.reset();
   t=0;while(a.automatic&&++t<500){a.step(.033);if(!onRing(a.pos)&&!deck(nearRoad(a.pos)))return 26;}
   if(hd(a.pos,marks[8])>.35)return 27;
   fprintf(stderr,"West lookout deck edge and return to trail OK\n");
 }
 actor.init();actor.follow();actor.keys[13]=true;actor.step(.033);
 if(actor.automatic)return 9;actor.keys.reset();
 actor.fly();actor.keys[14]=true;
 for(int j=0;j<90;j++)actor.step(.033);
 actor.keys.reset();actor.fly();for(int j=0;j<130;j++)actor.step(.033);
 if(actor.mode!=0)return 10;
 fprintf(stderr,"steer / flight / landing OK\n");
}}
