// Keeps the same player, pose, view matrix and scene for live preview and photo output.
struct PhotoStudio{
 float angle=0,tilt=.075,d=3.92,yaw=0,height=1.04,pan=0;
 int lens=1,blur=1,ev=-1;
 bool portrait=true,previous=true;
 bool orbiting=false,pulling=false;
 float travel(){return pulling?8.f:12.f;}
 float pullFraction(){return smooth(min(1.f,elapsed/8.f));}
 float viewAngle(){return pulling?22.f+31.f*pullFraction():fields[lens];}
 float defocus(){return pulling?1.04f*(1.f-smooth(pullFraction()*2)):blur*.87f;}
 NSString *lensText(){
   if(pulling&&elapsed<8)return [NSString stringWithFormat:@"视角 %.0f°",viewAngle()];
   return @[@"广角",@"标准",@"长焦"][lens];
 }
 NSString *focusText(){
   if(pulling&&elapsed<8){
    if(defocus()<.03)return @"全景清晰";
    return orbiting?@"背景逐渐清晰":@"背景轻柔";
   }
   return @[@"全景清晰",@"背景轻柔",@"人像虚化"][blur];
 }
 float elapsed=0,origin=0;
 void frameAt(float u){
   float f=.33f*u+.67f*smooth(u);
   if(pulling){
     f=smooth(u);
     angle=origin+.146f*(1.f-f);
     d=2.63f+2.29f*f;tilt=.031f-.008f*f;
     height=1.392f-.032f*f;pan=-.062f*(1.f-f);
     return;
   }
   angle=origin+2.19f+1.654f*f;
   d=3.96f-1.25f*f-.72f*sinf(PI*f);
   tilt=.115f-.18f*f;
   height=1.11f+.19f*f+.18f*sinf(PI*f);
 }
 void reveal(){
   origin=angle;
   if(hd(actor.pos,marks[17])<3)origin=::angle(cataracts[1].base-actor.pos);
   yaw=PI-origin;pulling=true;elapsed=0;orbiting=true;actor.keys.reset();
   lookLens=true;pan=0;lens=0;blur=0;portrait=true;framing=0;
   frameAt(0);
 }
 void beginOrbit(){
    pulling=false;
    // The camera is anchored to the subject. A second pass starts from the same heading.
    origin=-yaw;elapsed=0;orbiting=true;actor.keys.reset();
    lookLens=true;pan=0;lens=1;blur=1;portrait=true;
    if(posing==1)posing=8;
    frameAt(0);
 }
 float fields[3]={53,35,22};
 NSString *labelPose(){return @[@"",@"驻足",@"回望",@"听风",@"指远",@"漫步",@"取景",@"比耶",@"扶肩带"][posing];}
 int framing=0;
 void compose(int preset){
   orbiting=pulling=false;framing=preset;pan=0;
   if(preset==0){lens=0;d=4.92;tilt=.023;height=1.36;blur=0;}
   if(preset==1){lens=1;d=3.92;tilt=.075;height=1.04;blur=1;}
   if(preset==2){lens=2;d=2.63;tilt=.026;height=1.392;blur=2;}
 }
 void start(){
  orbiting=pulling=false;lookLens=false;previous=modern;modern=true;posing=1;
  angle=actor.theta;tilt=.075;d=3.92;height=1.04;pan=0;lens=1;
  yaw=-actor.heading;actor.keys.reset();framing=1;
  if(hd(actor.pos,marks[17])<3){
    compose(0);angle=::angle(cataracts[1].base-actor.pos);yaw=PI-angle;lookLens=true;
  }
 }
 void stop(){orbiting=pulling=false;lookLens=false;modern=previous;posing=0;actor.keys.reset();}
 void tick(float dt){
   actor.clock+=dt;
   if(orbiting){
     elapsed+=dt;frameAt(min(1.f,elapsed/travel()));
     if(elapsed>=travel())orbiting=false;
     return;
   }
   auto key=[&](int a,int b){return int(actor.keys[a])-int(actor.keys[b]);};
   angle+=key(124,123)*dt;tilt=clamp(tilt+key(125,126)*dt,-.49f,.95f);
   yaw+=key(12,14)*dt*1.35;
   height=clamp(height+key(13,1)*dt*.55f,.42f,2.1f);
   pan=clamp(pan+key(2,0)*dt*.63f,-1.62f,1.62f);
 }
 void drag(float x,float y){orbiting=false;angle+=x*.005;tilt=clamp(tilt+y*.004f,-.49f,.95f);}
 void zoom(float v){orbiting=false;d=clamp(d*expf(-v*.011f),1.22f,12.f);}
 Shot camera(){
  Shot s;s.mode=0;s.man=actor.pos;s.yaw=yaw;
  s.fov=viewAngle();s.blur=defocus();
  s.exposure=ev*.25f;
  P f=facing(angle);s.target=s.man+Y*height+lateral(f)*pan;
  s.eye=s.target+(Y*sinf(tilt)-f*cosf(tilt))*d;
  s.eye.y=max(s.eye.y,elev(s.eye)+.26f);
  return s;
 }
 void capture(Shot cam,bool snapshot=false){
  int w=W,h=H;

  auto c=color,dep=depth,r=refl,z=reflDepth,im=output;
  if(snapshot)resizeFrame(1920,1080);
  else resizeFrame(portrait?2160:3840,portrait?3840:2160);
  render(cam,actor.clock);takePhoto();
  W=w;H=h;color=c;depth=dep;refl=r;reflDepth=z;output=im;
 }
} studio;
