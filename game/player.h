#include <unistd.h>
NSString *msg=nil;double until=0;
void notice(NSString *s){msg=s;until=CFAbsoluteTimeGetCurrent()+2.85;}
NSString *metres(float m){return m>=1000?[NSString stringWithFormat:@"%.2f km",m*.001]:[NSString stringWithFormat:@"%.0f m",m];}
P safe(P p){p.x=clamp(p.x,220.f,15600.f);p.z=clamp(p.z,220.f,10100.f);return p;}
bool dry(P p){auto n=nearRoad(p);
 for(auto &s:cataracts)if(s.bowl(p)>.43f&&(n.i<0||n.dist>edges[n.i].width+.36f))return false;
 return coast(p)>.6||n.i>=0&&n.dist<=edges[n.i].width;}
#include "footsteps.h"
struct Player{
 P pos=O;P departure=O;float leaveYaw=0;
 Route route;
 int mode=0,station=-1,stage=0;
 bool loopTour=false;
 // A rotated scenic circuit. Each leg goes through the same route finder and
 // movement controller as a single map selection. Never move the actor here.
 static constexpr int visits[21]={7,6,9,10,11,12,19,20,18,17,16,14,13,15,1,0,2,5,3,4,8};
 int itinerary=-1,visited=0;
 bool tourPaused=false;
 float dwell=0;
 bool touring()const{return itinerary>=0;}
 void endTour(){itinerary=-1;tourPaused=false;dwell=0;}
 void nextLeg(){
  if(visited==21){endTour();automatic=false;notice(@"全景游览结束　·　已走过 21 处");return;}
  route.set(pos,visits[(itinerary+visited)%21]);
  automatic=true;dwell=0;wait=0;
 }
 void tour(){
  if(touring()){endTour();automatic=false;notice(@"已结束全景游览");return;}
  if(mode||stage){notice(@"回到步道后按 Y 开始全景游览");return;}
  int first=0;float best=1.e10f;
  for(int j=0;j<21;j++){
    Route r;r.set(pos,visits[j]);if(r.left<best){best=r.left;first=j;}
  }
  loopTour=false;visited=0;itinerary=first;tourPaused=false;
  if(best<.3){visited=1;scenicView(visits[first]);}
  nextLeg();
  notice(@"全景游览　·　经过 21 处　　空格暂停　　Y 结束");
 }
 void pauseTour(){
  tourPaused=!tourPaused;automatic=!tourPaused&&dwell<=0;
  notice(tourPaused?@"全景游览暂停　·　空格继续":@"继续沿路游览");
 }
 bool first=false,fast=false,automatic=false,returning=false,down=false,hide=false;
 bitset<256>keys;
 float clock=0,theta=0,pitch=.127,zoom=1,heading=0,phase=0,speed=0,wait=0,refresh=0;
 float gaze=0,pan=0,tilt=0;
 float altitude=0,boatV=0,railDir=0,airBlend=0;
 vector<P>trace;
 void init(){
   suv.reset();P f=gateIn();
   pos=on(marks[0]-f*18.6f-lateral(f)*.49f);
   route.set(pos,2);theta=heading=angle(f);pitch=-.018f;zoom=1.28f;
 }
#ifdef TESTING
 void portraitStart(){
   suv.reset();
   pos=marks[7];route.set(pos,6);theta=heading=angle(route.look(pos,9)-pos);
 }
#endif
 bool byCar()const{return !stage&&!mode&&hd(pos,suv.at)<3.45f&&abs(pos.y-suv.at.y)<2.1;}
 void updateGoal(Route &r,int i){
   if(mode==4)r.motor(pos,i);else r.set(pos,i,suv.exitPoint());
 }
 // Explicit map teleport. A normal map selection never calls this function.
 void teleport(int i){
   bool toCar=i==29;
   if(i<0||(!toCar&&i>=marks.size()))return;
   float t=clock,miles=suv.trip;
   *this=Player{};clock=t;ridePosition=-1;
   suv.active=false;suv.vel=suv.steer=suv.lean=suv.tilt=0;suv.turnT=-1;suv.braking=false;
   if(toCar){
     suv.at=on(suv.at);
     pos=suv.exitPoint();
     if(suv.inside(pos)){
       mode=4;pos=suv.at;suv.active=true;theta=heading=suv.yaw;
       notice(@"车旁没有空地，已回到驾驶座");return;
     }
     theta=heading=suv.yaw;
     notice(@"已到停车处　·　E 上车");return;
   }
   if(i==0){
     init();suv.trip=miles;
     notice(@"已回到西大门　·　向前走到车旁，按 E 上车");return;
   }
   Route transfer;transfer.motor(suv.at,i);
   pos=on(marks[i]);
   // Park only on an accessible carriageway, never on a boardwalk or pier.
   if(!transfer.trail.empty()){
     P stop=transfer.trail.front();
     auto n=asphaltNear(stop,true);
     if(n.i>=0){
       auto &edge=edges[n.i];
       P d=norm(edge.d);
       if(n.t>edge.L*.5f)d=-d;
       if(hd(stop,pos)<4.f){
         auto shoulder=asphaltNear(stop+d*9.5f,true);
         if(shoulder.i>=0&&hd(shoulder.q,pos)>3.65f){
           stop=shoulder.q;
           d=norm(edges[shoulder.i].d)*(simd_dot(d,edges[shoulder.i].d)>=0?1:-1);
         }else stop=on(stop+d*3.35);
       }
       P shifted=on(stop+lateral(d)*.83f);
       if(asphaltNear(shifted).dist<1.6f&&hd(shifted,pos)>4&&dry(shifted)&&!entranceBlocked(shifted))stop=shifted;
       suv.at=on(stop);suv.yaw=angle(d);
     }
   }
   heading=theta=angle(dirAt(i));
   if(i==7)heading=theta=angle(marks[6]-pos);
   scenicView(i);
   if(gaze>0){heading=theta=pan;pitch=tilt;gaze=0;}
   if(i==25){heading=theta=angle(-Z+.44f*X);pitch=.11f;zoom=.82f;}
   if(i==3){pitch=-.05f;zoom=.94f;}
   if(i==17){pitch=-.16f;zoom=1.3;}
   if(i==14)heading=theta=angle(dirAt(i));
   if(i==1||i==2){heading=theta=angle(lateral(dirAt(i))+.54f*dirAt(i));zoom=1.08;}
   if(i==11||i==12||i==18)pitch=.17f;
   notice([NSString stringWithFormat:@"已传送至%@　·　M 地图可直接回车旁",title(i)]);
 }
 void findCar(){
   if(mode||stage)return;
   if(byCar()){notice(@"车就在旁边　·　按 E 上车");return;}
   endTour();loopTour=false;route.set(pos,29,suv.exitPoint());automatic=true;wait=0;
   notice(@"沿路返回停车处　·　WASD 接手");
 }
 void turnCar(){
   if(mode!=4)return;
   if(suv.turning()||abs(suv.vel)>.15f){notice(@"请先按住空格刹停，松开后再按 U");return;}
   if(!suv.beginTurn()){notice(@"请先把车移到路中间再掉头");return;}
   automatic=false;wait=0;notice(@"正在掉头　·　按空格中止");
 }
 void drive(){
   if(suv.turning())return;
   if(mode!=4)return;
   if(automatic){automatic=false;notice(@"已切回手动驾驶");return;}
   if(route.goal<0){notice(@"先按 M 选目的地");return;}
   route.motor(pos,route.goal);
   if(route.left<.8){notice(@"已到停车点　·　E 下车");return;}
   P toward=route.look(pos,5.8)-pos;
   if(simd_dot(norm(toward),facing(heading))<-.42f){notice(@"路线在车后　·　停车按 U 掉头后再按 X");return;}
   automatic=true;wait=0;notice(@"沿公路巡航　·　WASD 接手　空格制动");
 }
 void selectGoal(int i){
   endTour();loopTour=false;automatic=false;updateGoal(route,i);
   if(mode==4){notice([NSString stringWithFormat:@"至%@　行车 %@　步行 %@　·　X 巡航",title(i),metres(route.left),metres(route.walkLeft)]);return;}
   notice(route.left<.5?@"已在这里":mode==0?[NSString stringWithFormat:@"前往%@　·　空格开始沿路行进",title(i)]:@"路线已标记，回到步道后可按空格跟随");
 }
 void follow(){
  if(mode==4){automatic=false;return;}
  if(touring()){pauseTour();return;}
  if(mode||stage){notice(@"回到步道后可跟随路线");return;}
  if(automatic){automatic=false;return;}
  if(route.goal<0){notice(@"按 M 选择想去的地方");return;}
  if(!loopTour)updateGoal(route,route.goal);
  if(route.left<.5){notice(@"已在这里");return;}
  automatic=true;wait=0;
 }
 void turn(float a,float b){
  if(a||b)wait=2.1;
  theta+=a;pitch=clamp(pitch+b,-1.16f,1.42f);
 }
 void fly(){
  if(mode==4){notice(@"停车下车后可起飞");return;}
  if(stage||mode==1||mode==3)return;
  automatic=false;
  if(mode==0){endTour();loopTour=false;departure=pos;leaveYaw=-heading;mode=2;altitude=0;down=false;notice(@"自由飞行　·　E 升高   Q 下降   F 落地");}
  else if(walkspace::vacant(on(pos))){down=!down;if(down)notice(@"就地下降");}
  else notice(@"下方有障碍或水面，请移到空地降落");
 }
 int nearby(){
  if(mode||stage)return -1;
  for(int s:{5,22,11,12,18})if(hd(pos,marks[s])<23&&(s==5||s==22||moored[s==11?0:s==12?1:2].y>0))return s;
  return -1;
 }
 bool atLoop(){return !stage&&!mode&&!automatic&&hd(pos,marks[8])<2.1&&skyway>=0;}
#ifdef TESTING
 void walkToGlass(){
   assert(loopTour);
   int ticks=0;
   // Remaining distance to the loop origin. The route starts on the viewing ring.
   fast=false;
   while(automatic&&route.left>1512&&++ticks<3000)step(1./30);
   assert(automatic&&route.left<1513&&route.left>1510);
   float section=0;bool found=false;
   for(auto &e:edges)if(e.lane==skyway){
     if(simd_distance(pts[e.b],route.path[route.ptr])<.17f){
       fprintf(stderr,"Deck shot, arc %.1f, remaining %.1f m\n",section,route.left);
       found=section>829&&section<930;break;
     }
     section+=e.L;
   }
   assert(found);
 }
#endif
 void loop(){
  auto &v=ways[skyway].nodes;
  size_t n=v.size()-1,at=find(v.begin(),v.end(),indexPOI[8])-v.begin();
  route.cancel();route.goal=8;route.path.push_back(pos);
  if(hd(pos,marks[8])>.3)route.path.push_back(marks[8]);
  for(size_t j=1;j<=n;j++)route.path.push_back(pts[v[(at+j)%n]]);
  route.update(pos);loopTour=automatic=true;wait=0;
  notice(@"沿竹尖漫步绕行约 1.69 公里　·　空格暂停");
 }
 P pier(){return moored.at(station==11?0:station==12?1:2);}
 bool upperStop(){return station==22;}
 bool lift(){return station==5||station==22;}
 void use(){
  if(mode==4){
    if(suv.turning()||abs(suv.vel)>.32f){notice(@"按住空格刹停后再按 E 下车");return;}
    P exit=suv.exitPoint();
    if(suv.inside(exit)){notice(@"车旁空间不足，请向前移动一点再下车");return;}
    seatFrom=camera();seatBlend=1;
    automatic=false;suv.active=false;suv.vel=0;suv.braking=false;
    mode=0;pos=exit;theta=heading=suv.yaw;first=false;zoom=1;pitch=.083f;keys.reset();
    if(route.goal>=0)route.set(pos,route.goal);
    notice(@"已停车　·　空格继续步行　Q 沿路返回车旁");return;
  }
  if(byCar()){
    seatFrom=camera();seatBlend=1;
    endTour();loopTour=automatic=false;keys.reset();pos=suv.at;theta=heading=suv.yaw;
    mode=4;first=false;suv.active=true;wait=gaze=0;speed=0;pitch=.166f;zoom=1;
    if(route.goal==29)route.cancel();
    if(route.goal>=0)route.motor(pos,route.goal);
    notice(@"W 前进　S 倒车　A D 转向　空格制动　V 车内视角");return;
  }
  if(mode==1){returning=true;return;}
  if(mode||stage)return;
  if(atLoop()){endTour();loop();return;}
  station=nearby();
  if(station<0){notice(hd(pos,suv.at)<24?@"再走近一些，靠近车辆按 E 上车":@"在索道站或湖边码头附近按 E 搭乘");return;}
  endTour();automatic=false;stage=1;wait=0;
  if(lift())ridePosition=upperStop()?1:0;
 }
 void scenicView(int i){
    if(wait>0)return;
    if(i==29){gaze=1.3;tilt=.105f;pan=angle(suv.at-pos);return;}
    P f=dirAt(i);tilt=.113f;
    if(i==6){f=-X;tilt=-.45f;}
    else if((i==11||i==12||i==18)&&moored[i==11?0:i==12?1:2].y>0){f=moored[i==11?0:i==12?1:2]-pos;tilt=.055f;}
    else if(i==3||i==17||i==1||i==2){f=i==17?lateral(f)+f*.14:lateral(f);tilt=i==17?-.169f:-.067f;}
    else if(i==9||i==10){f=i==9?norm(f*.79-Z):fortAxis;tilt=i==10?-.13:.063;}
    else if(i==16){f=norm(X+Z*.6);tilt=.142;}
    else if(i==5||i==22){f=rail*(i==5?1:-1);tilt=-.155;}
    else if(i==13){f=templeAxis;tilt=-.386f;}
    else if(i==15){f=lookoutDir;tilt=-.068;}
    else if(i==8||i==4||i==14){f=i==4||i==8?Z:-Z;tilt=.19;}
    else return;
    gaze=1.86;pan=angle(f);
 }
 void aim(P g,float dt,float rate=6){
   if(len(g)<.02)return;
   float a=angle(g);heading=orient(heading,a,1-expf(-dt*13));
   if(wait<=0)theta=orient(theta,a,1-expf(-dt*rate));
 }
 void motion(float d,float dt){
   float goal=d<.0005?0:clamp((d/dt-.22f)/4.3f,.33333f,1.f);
   speed=mix(speed,goal,1-expf(-dt*14));
   phase+=min(2.36f*dt,d/(goal>.84?3.12f:goal>.45?2.16f:1.55f));
 }
 void foot(P to,float dt){
   float h=elev(to);
   to.y=clamp(h,pos.y-dt*max(7.f,hd(to,pos)/dt*.58f),pos.y+dt*max(7.f,hd(to,pos)/dt*.58f));
   pos=to;
 }
 void transfer(float dt){
   // Move along the pier or station platform one step at a time.
   P p=marks[station],v=lift()?car(upperStop()?1:0):pier();
   P to=stage==2?v:p;
   P g=to-pos;float d=simd_length(g),step=min(d,dt*(fast?12.f:4.7f));
   aim(g,dt);motion(step,dt);
   if(d>.0001)pos+=g*(step/d);
   if(stage==1&&step<d)pos.y=elev(pos);
   if(step<d)return;
   if(stage==1){stage=2;return;}
   if(stage==3){
    stage=0;station=-1;ridePosition=-1;if(route.goal>=0)route.set(pos,route.goal);return;
   }
   stage=0;
   if(lift()){
     mode=3;railDir=upperStop()?-1:1;
     notice(@"索道已出发　·　拖动环视   V 车厢内外   Shift 加速");
   }else{
     mode=1;trace={pos};returning=false;boatV=0;
     notice(@"W S 划行或倒划　·　A D 转向　·　E 循原路返航");
   }
 }
 float pace(){return keys[7]?75.f:fast?20.f:5.15f;}
 void step(float dt){
  clock+=dt;wait-=dt;refresh-=dt;seatBlend=max(0.f,seatBlend-dt/.74f);
  float dz=(int)keys[13]-keys[1],dx=(int)keys[2]-keys[0],dy=(int)keys[14]-keys[12];
  turn(((int)keys[124]-keys[123])*dt*1.63,((int)keys[125]-keys[126])*dt*1.05);
  
  if(dx||dz||automatic||mode||stage||wait>0)gaze=0;
  if(gaze>0){
    theta=orient(theta,pan,1-expf(-dt*2.62));
    pitch=mix(pitch,tilt,1-expf(-dt*2.62));
    heading=orient(heading,pan,1-expf(-dt*3.71));gaze-=dt;
  }
  airBlend=clamp(airBlend+(mode==2&&!down?1:-1)*dt*1.47f,0.f,1.f);
  P f=facing(theta),move=f*dz+lateral(f)*dx,old=pos;
  if(stage){transfer(dt);return;}
  if(mode==4){
    bool assisted=automatic;
    suv.tick(dt,dz,dx,keys[49],fast,automatic,route);
    pos=suv.at;heading=suv.yaw;
    if(assisted&&!automatic&&route.left<.8)notice(route.walkLeft>1?@"公路段结束　·　按 E 下车，再按空格步行":@"已抵达　·　按 E 下车");
    if(wait<=0)theta=orient(theta,heading,1-expf(-dt*(first?13.6f:4.8f)));
    if(!automatic&&route.goal>=0&&refresh<=0){route.motor(pos,route.goal);refresh=.32f;}
    return;
  }
  if(mode==3){
   ridePosition=clamp(ridePosition+dt*railDir*(keys[7]?75.f:fast?38.f:8.f)/railway,0.f,1.f);
   pos=car(ridePosition);aim(rail*railDir,dt,2.1);turn(dx*dt,0);
   if(ridePosition==0||ridePosition==1){station=upperStop()?5:22;mode=0;stage=3;notice([NSString stringWithFormat:@"%@　·　已到站",title(station)]);}
   return;
  }
  if(mode==1){
   if(returning){
    float budget=dt*(fast?18:6);
    while(!trace.empty()&&budget>0){
     P to=trace.back();float d=hd(pos,to);aim(to-pos,dt);
     if(d<=budget){budget-=d;pos=to;trace.pop_back();}else{pos+=norm(to-pos)*budget;break;}
    }
    if(trace.empty()){mode=0;stage=3;}
   }else{
    heading+=dx*dt*1.08;if(dx)theta=orient(theta,heading,dt*6.2);
    boatV=mix(boatV,dz*(fast?7.81f:3.64f),1-expf(-dt*3.1));
    P a=pos+facing(heading)*boatV*dt;
    if(coast(a)<-3&&nearRoad(a).dist>4.1){pos=a;if(hd(trace.back(),a)>.9)trace.push_back(a);}
    else {boatV=0;if(until<CFAbsoluteTimeGetCurrent())notice(@"临岸了　·　请倒划或转向");}
   }
   return;
  }
  if(mode==2){
    if(dy||dx||dz)down=false;
    float pace=keys[7]?300.f:fast?99.f:16.f;
    P next=safe(pos+norm(move)*dt*pace);
    float base=max(elev(next),waterY(next)*(coast(next)<0?1:0));
    float diff=down?-max(9.f,altitude*1.72f):dy*pace;
    pos=next;
    pos.y=clamp(pos.y+diff*dt,base,base+2300.f);
    altitude=pos.y-base;
    if(down&&altitude<=.02&&airBlend==0){mode=0;down=false;notice(@"已落地");}
  }else{
    if(dx||dz){endTour();loopTour=automatic=false;}
    if(touring()){
     if(tourPaused){motion(0,dt);return;}
     if(dwell>0){
      dwell-=dt*(keys[7]?3:1);
      if(dwell<=0)nextLeg();
      motion(0,dt);return;
     }
    }
    if(automatic){
     float budget=dt*pace();
     P g=route.look(pos,clamp(pace()*.53f,5.f,24.f))-pos;
     aim(g,dt,4.35);
     if(wait<=0)pitch=mix(pitch,.136,1-expf(-dt*1.87));
     P work=pos;
     while(budget>0&&route.ptr<route.path.size()){
       P target=route.path[route.ptr];float dist=hd(target,work);
       P end=dist>budget?work+norm(target-work)*budget:target;
       if(!walkspace::freeLeg(work,end)){
         if(walkspace::detour(work,route))break;
         automatic=false;if(touring())tourPaused=true;
         notice(@"前方有障碍　·　请绕开后再按空格");break;
       }
       if(dist>budget){work=end;break;}
       work=target;budget-=dist;route.ptr++;
     }
     foot(work,dt);route.update(pos);
     if(route.ptr>=route.path.size()){
       loopTour=automatic=false;
       scenicView(route.goal);
       if(touring()){visited++;dwell=3.25f;}
       notice([NSString stringWithFormat:@"抵达　·　%@",title(route.goal)]);
     }
    }else{
     P next=safe(pos+norm(move)*dt*(fast?6.83:2.86));
     if(dx||dz){
       P step=walkspace::moveFoot(pos,next);
       if(hd(pos,step)<.001f&&!dry(next)&&until<CFAbsoluteTimeGetCurrent())notice(@"前方水域　·　可在码头乘筏");
       foot(step,dt);
     }else foot(pos,dt);
     if(dx||dz)heading=orient(heading,angle(move),1-expf(-dt*14));
    }
    motion(hd(old,pos),dt);
  }
  if(!touring()&&!loopTour&&!automatic&&route.goal>=0&&refresh<=0){updateGoal(route,route.goal);refresh=.34;}
 }
 Shot seatFrom{};
 float seatBlend=0;
 Shot camera(){
  Shot s=rawCamera();
  if(seatBlend>0){
    float w=smooth(seatBlend);
    s.eye+=(seatFrom.eye-s.eye)*w;s.target+=(seatFrom.target-s.target)*w;
    s.fov=mix(s.fov,seatFrom.fov,w);
  }
  return s;
 }
 Shot rawCamera(){
  Shot s;s.mode=mode;s.departure=departure;s.leaveYaw=leaveYaw;s.man=pos;s.phase=phase;s.speed=speed;s.yaw=-heading;
  P f=facing(theta),back=-f*cosf(pitch)+Y*sinf(pitch);
  if(mode==1)s.man.y+=.018*sin(clock*2.35);
  if(mode==4){
    P along=roadForward(),right=lateral(facing(heading)),up=cross3(right,along);
    float amount=abs(suv.vel)/21.f;
    float look=clamp(pitch,-.21f,.66f);
    if(first){
      s.hideBody=true;s.fov=78;
      s.eye=pos+up*1.442f-right*.376+along*.145f;
      s.target=s.eye+unit(f+Y*(along.y-look*.49f))*9;
    }else{
      s.fov=54+amount*6;
      float reach=clamp(zoom,.68f,1.58f)*(6.36f+amount*.53f);
      P aim=pos+Y*1.32+along*(1.09+amount*1.9);
      s.eye=pos+Y*(1.56f+reach*sinf(look))-f*(cosf(look)*reach);
      s.eye.y=max(s.eye.y,elev(s.eye)+1.15f);
      s.target=aim;
    }
    return s;
  }
  P center=s.man+Y*(mode==1?1.06:mode==3?1.12:1.30);
  float d=(mode==3?8.6:mode==1?6.9:4.23)*zoom;
  s.eye=center+back*d;
  if(mode==3){
    s.fov=52;float stationDist=min(ridePosition,1-ridePosition)*railway;
    if(stationDist<14)s.eye.y=min(s.eye.y,center.y+2);
  }
  s.eye.y=max(s.eye.y,elev(s.eye)+.43f);
  if(mode==0&&!first&&hd(pos,suv.at)<16.f){
   // Pull the camera forward if a parked car is between the lens and the hiker.
   P ray=s.eye-center;
   for(int i=1;i<=38;i++){
    P test=center+ray*(i/38.f);
    if(suv.inside(test)&&test.y<suv.at.y+1.95){
      s.eye=center+ray*(max(.40f,i-2.f)/38.f);
      s.eye.y=max(s.eye.y,pos.y+1.6f);break;
    }
   }
  }
  if(mode==0&&!first){
   auto path=nearRoad(pos);
   if(path.i>=0&&path.dist<3.6&&edges[path.i].kind>=3){
    float side=abs(simd_dot(lateral(edges[path.i].d),f));
    float high=smooth((side-.29)/.58)*smooth((4.8-path.dist)/2.2);
    s.eye.y=max(s.eye.y,pos.y+1.68f+high*1.32f);
    if(edges[path.i].kind==5&&hd(pos,marks[10])>8){
      // Stay below the rock lip when the trail bends and the camera passes the railing.
      P view=s.eye-center;
      float limit=min(1.f,1.37f/max(.001f,abs(simd_dot(lateral(edges[path.i].d),view))));
      s.eye=center+view*limit;
      P ground=nearRoad(s.eye).q;
      s.eye.y=clamp(s.eye.y,ground.y+1.52f,ground.y+2.42f);
    }
    if(hd(pos,marks[10])<12&&simd_dot(f,fortAxis)>.6f){
      float apron=smooth((12-hd(pos,marks[10]))/7)*smooth((simd_dot(f,fortAxis)-.6)/.33);
      center.y+=apron*1.085;
      P close=s.man-f*min(1.47f,d);
      s.eye.x=mix(s.eye.x,close.x,apron);s.eye.z=mix(s.eye.z,close.z,apron);
      center+=f*(apron*1.86);
      s.fov+=apron*14;
      s.eye.y=mix(s.eye.y,max(elev(s.eye)+.43f,pos.y+1.94f+min(.3f,pitch)*1.6f),apron);
    }
   }
  }
  if(mode==0&&!first&&hd(pos,marks[17])<9){
    float align=smooth((simd_dot(f,norm(cataracts[1].base-pos))-.6f)/.32f)*smooth((9-hd(pos,marks[17]))/6);
    center.y+=align*.76f;s.fov+=align*3;
  }
  // Once the camera rests on the approach, keep the ridge visible as the viewer tilts up.
  if(mode==0&&!first&&hd(pos,marks[13])<12){
    float align=smooth((simd_dot(f,templeAxis)-.62)/.35)*smooth((12-hd(pos,marks[13]))/9);
    float gazeUp=align*smooth((-pitch-.012)/.37);
    center.y+=gazeUp*(1.17+.083*d);
    s.fov+=gazeUp*(8.4f+5.2f*smooth((9-d)/4));
  }
  if(mode==0&&!first&&hd(pos,marks[0])<36.f){
   float front=smooth((simd_dot(f,gateIn())-.6f)/.36f)*smooth(-simd_dot(pos-marks[0],gateIn())/8.f);
   s.eye.y=max(s.eye.y,pos.y+front*1.59f);
   center.y+=front*.484f;
  }
  s.target=center;
  if(mode==2||airBlend>0){
    float t=smooth(airBlend);s.eye=s.eye*(1-t)+(pos+Y*1.64)*t;
    s.target=s.eye-back*(1+4*(1-t));s.fov=53+6*t;
  }
  if(first&&mode!=2){s.hideBody=true;s.eye=s.man+Y*(mode==3?1.38:1.617)+f*.26;s.target=s.eye-back*5;s.fov=68;}
  return s;
 }
} actor;
