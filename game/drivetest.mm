#define TESTING
#include "main.mm"
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);actor.init();
 atlasBg=[[NSImage alloc]initWithContentsOfFile:@"assets/sat.png"];
 if(sites.count!=29||!atlasBg)return 8;
 NSString *folder=argc>1?[NSString stringWithUTF8String:argv[1]]:@"/tmp/zh10/shots";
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

 auto g=[[Game alloc]initWithFrame:NSMakeRect(0,0,1280,720) device:dev];
 auto press=[&](int k){
   [g keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"" charactersIgnoringModifiers:@"" isARepeat:NO keyCode:k]];
   [g keyUp:[NSEvent keyEventWithType:NSEventTypeKeyUp location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"" charactersIgnoringModifiers:@"" isARepeat:NO keyCode:k]];
 };
 float roadKM=0;int num=0;
 for(auto &e:edges)if(e.kind==1){roadKM+=mapDistance(pts[e.a],pts[e.b])*.001f;num++;}
 fprintf(stderr,"Carriageways %.3f km / %d links\n",roadKM,num);
 for(int i=0;i<29;++i){
   Route test;test.motor(suv.at,i);
   assert(test.goal==i&&test.left<90000&&test.walkLeft<30000);
   for(auto p:test.path)assert(asphaltNear(p).dist<2.35);
   assert(hd(test.trail.back(),marks[i])<.02);
   assert(hd(test.path.back(),test.trail.front())<.01);
 }
 fprintf(stderr,"29 driving routes include continuous onward walks PASS\n");
 auto step=[&](int count){for(int i=0;i<count;i++)actor.step(1./30);};

 auto input=[&](int k,int n){actor.keys[k]=true;step(n);actor.keys.reset();};
 fprintf(stderr,"West approach marks %.2f vehicle %.2f initial goal %.1fm\n",hd(actor.pos,marks[0]),hd(actor.pos,suv.at),actor.route.left);
 frame(@"Start",true);frame(@"Gate");
 input(13,57);assert(actor.byCar());frame(@"Door");
 press(14);assert(actor.mode==4);step(26);frame(@"Chase",true);auto view=actor.theta;
 actor.theta+=.8;frame(@"SUV");actor.theta+=2.63;frame(@"Front");actor.theta=view;
 press(9);assert(actor.first);frame(@"Seat",true);press(9);
 input(13,79);actor.use();assert(actor.mode==4);frame(@"Pass");
 input(13,112);frame(@"Road",true);press(9);frame(@"Rear",true);press(9);
 input(49,44);assert(abs(suv.vel)<.1);press(14);assert(!actor.mode);step(26);
 P at=suv.at;frame(@"Park");actor.theta=angle(at-actor.pos);frame(@"ParkView");actor.theta=actor.heading;
 input(13,140);assert(hd(at,suv.at)<.01);actor.findCar();actor.keys[7]=true;for(int i=0;i<1000&&actor.automatic;i++)step(1);
 actor.keys.reset();assert(actor.byCar());actor.use();assert(actor.mode==4);
 input(1,24);assert(suv.vel<-.25);input(49,40);
 float yaw=suv.yaw;actor.keys[13]=true;actor.keys[0]=true;step(27);actor.keys.reset();assert(suv.yaw<yaw-.05f);
 input(49,20);press(46);assert(mapOpen);
 NSPoint destination=NSMakePoint(930,485);
 assert(targetAt(destination)==3);
 actor.updateGoal(hover,targetAt(destination));assert(hover.walkLeft>0);
 pickMap(destination);assert(!mapOpen&&actor.route.goal==3&&actor.route.walkLeft>0);press(7);assert(actor.automatic);
 press(46);assert(mapOpen);frame(@"Map",true);press(46);assert(!mapOpen);
 int frames=0;float worst=0;
 while(actor.automatic&&++frames<15000){
  P p=actor.pos;actor.fast=true;step(1);float d=hd(actor.pos,p);worst=max(d,worst);
  if(frames==160)frame(@"Assisted",true);
  if(d>.98f||asphaltNear(actor.pos).dist>2.69){fprintf(stderr,"leap %.3f at %.2f %.2f\n",d,actor.pos.x,actor.pos.z);return 34;}
 }
 fprintf(stderr,"Drive %.2f m, %d ticks, max %.3f left %.2fm, walk %.2fm\n",suv.trip,frames,worst,actor.route.left,actor.route.walkLeft);
 assert(!actor.automatic&&suv.vel<.1&&actor.route.left<.8);
 frame(@"Trailhead",true);
 press(14);assert(!actor.mode);press(49);actor.keys[7]=true;
 for(int i=0;i<1100&&actor.automatic;i++){step(1);assert(!suv.inside(actor.pos));}
 assert(hd(actor.pos,marks[3])<.4f);
 press(12);for(int i=0;i<1100&&actor.automatic;i++){step(1);assert(!suv.inside(actor.pos));}
 assert(actor.byCar()&&hd(suv.at,marks[3])>10);
 press(14);assert(actor.mode==4);step(25);actor.selectGoal(0);
 press(7);assert(!actor.automatic);
 P park=suv.at;float original=suv.yaw;
 press(32);assert(suv.turning());
 float turnDist=0;
 for(int k=0;k<170;++k){
   P previous=suv.at;step(1);
   assert(hd(previous,suv.at)<.09);turnDist+=hd(previous,suv.at);
   if(k==71)frame(@"Turn",true);
 }
 assert(!suv.turning()&&hd(park,suv.at)<.01&&abs(abs(suv.yaw-original)-PI)<.001);
 press(7);assert(actor.automatic);step(130);press(7);assert(!actor.automatic);
 fprintf(stderr,"U turn %.2fm, X resumes in opposite direction, X cancels PASS\n",turnDist);
 fprintf(stderr,"Parking, walking to valley and return on foot PASS\n");
 // Exercise assisted driving as well as the graph, from a fresh west gate each time.
 float longest=0,all=0,maxDelta=0;int stalled=0;
 for(int i=0;i<29;i++){@autoreleasepool{
   actor=Player{};actor.init();input(13,57);press(14);actor.selectGoal(i);
   actor.fast=true;press(7);
   if(!actor.automatic&&actor.route.left>.8){
     fprintf(stderr,"Route to %d starts behind vehicle, turn before leaving\n",i);
     press(32);assert(suv.turning());step(172);press(7);
   }
   int ticks=0;
   while(actor.automatic&&++ticks<70000){
     P p=suv.at;step(1);
     float delta=hd(p,suv.at);maxDelta=max(delta,maxDelta);
     if(delta>.69||asphaltNear(suv.at).dist>2.42){fprintf(stderr,"Bad step %d %d %.3fm\n",i,ticks,delta);return 24;}
   }
   if(suv.vel>.1||actor.route.left>.8||!ticks||ticks>=70000){
     fprintf(stderr,"Failed destination %d at %.3f m, %d ticks\n",i,actor.route.left,ticks);stalled++;
   }
   all+=suv.trip;longest=max(longest,suv.trip);
 }}
 fprintf(stderr,"Cruise from gate, 29 destinations, %d failed, %.2f km total, %.2f km longest, %.4fm max step\n",stalled,all*.001f,longest*.001f,maxDelta);
 // Check the map hit targets independently of the layout helpers.
 auto tp=[&](int i){
   press(46);assert(mapOpen);
   pickMap(NSMakePoint(1014+(i/15)*194,590-i%15*34));
   assert(!mapOpen&&!actor.mode&&!actor.stage&&!actor.automatic&&!actor.touring()&&!suv.active&&ridePosition<0);
   assert(hd(actor.pos,marks[i])<(i==0?19:.05)&&abs(elev(actor.pos)-actor.pos.y)<.05);
   assert(!suv.inside(actor.pos)&&asphaltNear(suv.at).dist<2.34f);
   if(i!=0)assert(actor.route.goal==-1);
 };
 for(int i=0;i<29;++i){@autoreleasepool{
   tp(i);step(1);
   if(getenv("ZHUHAI_TP_CONTACT"))frame([NSString stringWithFormat:@"Visit%02d",i],true);
   if(i==7)frame(@"TP",true);
   if(i==3)frame(@"TPValley",true);
   if(i==13)frame(@"TPTemple",true);
   if(i==8)frame(@"TPDeck",true);
   if(i==20)frame(@"TPEast",true);
   if(i==3){press(46);frame(@"TPMap",true);press(46);}
   press(46);pickMap(NSMakePoint(1121,116));
   assert(!mapOpen&&actor.byCar()&&!suv.inside(actor.pos));
   press(14);assert(actor.mode==4);
   input(13,16);
 }}
 tp(5);press(14);step(70);assert(actor.mode==3||actor.stage);
 tp(11);press(14);step(160);assert(actor.mode==1||actor.stage);
 tp(13);press(3);step(37);assert(actor.mode==2);
 tp(0);press(16);step(10);assert(actor.touring());
 tp(9);assert(!actor.touring());
 fprintf(stderr,"Map TP, all 29 buttons, parking returns and boarding PASS. Cleared driving, cable, raft, flight, tour.\n");
 return stalled?11:0;
}}
