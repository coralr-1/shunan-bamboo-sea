#define TESTING
#include "main.mm"
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);actor.portraitStart();
 atlasBg=[[NSImage alloc]initWithContentsOfFile:@"assets/sat.png"];
 if(sites.count!=29||!atlasBg)return 8;
 NSString *folder=argc>1?[NSString stringWithUTF8String:argv[1]]:@"/tmp/zh_qa3";
 [[NSFileManager defaultManager]createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
 Overlay *hud=[[Overlay alloc]initWithFrame:NSMakeRect(0,0,1280,720)];
 auto frame=[&](NSString *tag,bool ui=false){@autoreleasepool{
   render(posing?studio.camera():actor.camera(),actor.clock);
   NSBitmapImageRep *im=[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:W pixelsHigh:H bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:4*W bitsPerPixel:32];
   auto bytes=im.bitmapData;[output getBytes:bytes bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
   for(int i=0;i<W*H;i++)swap(bytes[i*4],bytes[i*4+2]);
   if(ui){
    until=0;
    NSImage *dst=[[NSImage alloc]initWithSize:NSMakeSize(1280,720)];
    [dst lockFocus];[im drawInRect:hud.bounds];[hud drawRect:hud.bounds];[dst unlockFocus];
    im=[NSBitmapImageRep imageRepWithData:dst.TIFFRepresentation];
   }
   [[im representationUsingType:NSBitmapImageFileTypeJPEG properties:@{NSImageCompressionFactor:@.95}]writeToFile:[folder stringByAppendingPathComponent:[tag stringByAppendingString:@".jpg"]] atomically:YES];
 }};
 auto step=[&](int count){for(int i=0;i<count;i++)actor.step(1./30);};
 frame(@"01",true);
 for(auto &e:edges)if(e.kind==5&&(e.a==1758||e.a==1748)){
   auto copy=actor;actor.pos=pts[e.a]+e.d*1.65;actor.first=true;actor.theta=actor.heading=angle(e.d);
   actor.pitch=.035-atanf(e.d.y);frame([NSString stringWithFormat:@"Cliff%d",e.a]);actor=copy;
 }
 for(auto &e:edges)if([waynames[e.lane][0] isEqualToString:@"忘忧谷溯溪"]){
   auto copy=actor;actor.pos=pts[e.a];actor.first=true;actor.theta=actor.heading=angle(e.d);
   actor.pitch=-.155-atanf(e.d.y);frame(@"ValleyGate");actor=copy;break;
 }
 studio.start();frame(@"Studio",true);
 for(int i=1;i<=8;i++){
   posing=i;lookLens=i==7||i==8;studio.yaw=PI-studio.angle-.47f;
   frame([NSString stringWithFormat:@"Pose%d",i]);
 }
 studio.stop();
 showEvidence=true;frame(@"Evidence",true);showEvidence=false;
 actor.theta+=PI;actor.zoom=.58;actor.pitch=.035;frame(@"Front");
 actor.theta-=PI;actor.pitch=.127;actor.zoom=1;
 actor.tour();frame(@"Tour",true);actor.tour();actor.selectGoal(6);P start=actor.pos;mapOpen=true;
 pickMap(NSMakePoint(1099,579-5*34));if(actor.route.goal!=20||mapOpen||hd(start,actor.pos))return 11;
 mapOpen=true;hover.set(actor.pos,20);frame(@"02",true);pickMap(broad.pt(marks[6]));if(actor.route.goal!=6)return 12;
 actor.follow();actor.fast=true;step(118);frame(@"03");actor.zoom=.65;frame(@"Hero");actor.zoom=1;sunlight=3;frame(@"Rain");sunlight=0;step(40);frame(@"04");step(56);frame(@"05");
 actor.turn(-.21,-.57);frame(@"06");actor.fly();actor.keys[14]=true;actor.fast=false;step(49);actor.keys[14]=false;
 actor.turn(0,.82);frame(@"07");actor.keys[1]=true;step(44);actor.keys.reset();frame(@"08");
 actor.fly();step(184);
 auto travel=[&](int i){
   actor.selectGoal(i);actor.keys[7]=true;actor.follow();int f=0;while(actor.automatic&&f++<15000)step(1);
   actor.keys.reset();if(hd(actor.pos,marks[i])>.5)exit(21);step(65);
 };
 travel(6);actor.theta=actor.heading=-PI*.5;actor.keys[13]=true;step(137);actor.keys.reset();
 fprintf(stderr,"Guanhai: gate distance %.2f rise %.2f\n",actor.pos.x-towerBase.x,actor.pos.y-towerBase.y);
 if(actor.pos.y-towerBase.y<1.24||actor.pos.x-towerBase.x<1.2)exit(25);
 actor.keys[1]=true;step(110);actor.keys.reset();
 travel(22);actor.use();actor.fast=true;step(520);actor.turn(-.46,.13);frame(@"09");actor.first=true;frame(@"10");actor.first=false;step(650);actor.fast=false;
 travel(12);actor.use();step(274);actor.keys[13]=true;step(110);actor.keys.reset();frame(@"11");actor.use();step(510);
 travel(11);actor.use();step(374);actor.keys[13]=true;step(100);actor.keys.reset();frame(@"12");actor.use();step(555);
 for(int i:{8,9,10,16,3,17,1,2,13,14,20,0,4,15,18,11}){
  travel(i);P f=dirAt(i);if(i==17||i==3||i==1)f=lateral(f);if(i==9||i==10)f=norm(f-Z*.77);
  if(i==16)f=norm(X+Z*.6);if(i==10)f=fortAxis;
  if(i==15)f=lookoutDir;
  if(i==4||i==8)f=Z;
  if(i==11||i==18)f=norm(moored[i==11?0:2]-actor.pos);
  actor.theta=angle(f);actor.pitch=i==13?-.397:i==17?-.16:i==10?-.21:i==9?.071:.12;
  actor.heading=actor.theta;if(i==13)actor.zoom=1.49;frame([NSString stringWithFormat:@"P%02d",i]);actor.zoom=1;
  if(i==10){actor.first=true;actor.pitch=-.327;actor.theta=angle(fortAxis)+.156;frame(@"Fort");actor.first=false;}
  if(i==10){
   P start=actor.pos;actor.theta=actor.heading=angle(fortAxis);actor.first=true;actor.fast=false;actor.keys[13]=true;
   step(116);actor.keys.reset();
   fprintf(stderr,"Tianbao fort: local z %.2f rise %.2f\n",fortLocal(actor.pos).z,actor.pos.y-start.y);
   if(actor.pos.y-start.y<1.27||fortLocal(actor.pos).z< -9.9||fortLocal(actor.pos).z> -9.64)exit(24);
   actor.keys[1]=true;step(102);actor.keys.reset();actor.first=false;travel(i);
  }
  if(i==13){
    P first=actor.pos;actor.theta=actor.heading=angle(templeAxis);actor.fast=false;actor.keys[13]=true;
    step(152);actor.keys.reset();
    float progress=simd_dot(actor.pos-first,templeAxis),rise=actor.pos.y-first.y;
    fprintf(stderr,"Longyin: walked %.2f m, rise %.2f m\n",progress,rise);
    if(progress<13.8||abs(rise-4.78f)>.15f)return 27;
    actor.keys[13]=true;step(82);actor.keys.reset();step(10);
    P altar=marks[13]+templeAxis*24.76+lateral(templeAxis)*5.25;
    actor.first=true;actor.theta=angle(altar-actor.pos);actor.pitch=-.155;frame(@"Courtyard");actor.theta=angle(-templeAxis);actor.pitch=-.405f;frame(@"ReverseGate");actor.first=false;
    actor.theta=actor.heading=angle(templeAxis);
    actor.keys[1]=true;step(234);actor.keys.reset();step(15);if(hd(first,actor.pos)>.25)return 28;
  }
  if(i==13||i==2){
    actor.fly();actor.keys[14]=true;step(i==13?19:8);actor.keys[14]=false;
    actor.theta=angle(dirAt(i));actor.keys[13]=true;step(i==13?68:11);actor.keys.reset();
    actor.theta=angle(i==13?-lateral(dirAt(i)):norm(-lateral(dirAt(i))-.5*dirAt(i)));if(i==13){actor.keys[1]=true;step(15);actor.keys.reset();}
    actor.pitch=i==13?.154:.153;
    frame(i==13?@"Hall":@"Museum");actor.fly();step(150);travel(i);
  }
  if(i==15){
   actor.keys[13]=true;step(333);actor.keys.reset();step(22);actor.pitch=.14;
   frame(@"W15");actor.theta=angle(-lookoutDir);actor.keys[13]=true;step(333);actor.keys.reset();step(10);
  }
  if(i==8||i==4){
   actor.fly();actor.keys[14]=true;step(i==8?103:61);actor.keys[14]=false;
   actor.theta=angle(i==8?norm(X*.5+Z):Z);actor.pitch=1.22;
   frame(i==8?@"A08":@"A04");
   actor.fly();step(160);
   if(i==8){actor.use();actor.walkToGlass();frame(@"G08");actor.keys[7]=true;while(actor.automatic)step(1);actor.keys.reset();}
  }
  if(i==11){actor.theta=angle(dirAt(11));actor.pitch=-.11;frame(@"Z11");
   actor.pitch=.131;actor.use();step(192);actor.keys[13]=true;step(128);actor.keys.reset();
   actor.theta=angle(marks[11]+Z*12-actor.pos);frame(@"L11");actor.use();step(665);}
  if(i==17||i==13||i==20||i==0){
   actor.theta=actor.heading=angle(dirAt(i));actor.pitch=i==13?-.38:-.22;
   if(i==17)actor.pos=on(marks[17]+dirAt(17)*21);actor.zoom=i==13?2.88:2.84;
   frame([NSString stringWithFormat:@"Z%02d",i]);actor.zoom=1;if(i==17)actor.pos=marks[17];
  }
 }
 fprintf(stderr,"Map clicks, movement, 2 lakes, cable and screenshots OK\n");
}}
