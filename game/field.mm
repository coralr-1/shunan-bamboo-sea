#define TESTING
#include "main.mm"
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);actor.init();
 atlasBg=[[NSImage alloc]initWithContentsOfFile:@"assets/sat.png"];
 if(sites.count!=29||!atlasBg)return 8;
 NSString *folder=argc>1?[NSString stringWithUTF8String:argv[1]]:@"/tmp/zh11/shots";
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
 frame(@"Gate",true);
 helpUntil=0;frame(@"Clean",true);
 press(48);assert(helpUntil>CFAbsoluteTimeGetCurrent());
 press(34);assert(W==1280&&H==720&&g.drawableSize.width==W);frame(@"Lite");
 press(34);assert(W==1920&&H==1080&&g.drawableSize.width==W);
 
 for(int i:{17,3,7,0,13}){
   actor.teleport(i);actor.clock=1.63;
   auto pic=[&](NSString *s,bool ui=false){frame([s stringByAppendingFormat:@"%d",i],ui);};
   pic(@"View");if(i==17||i==7){
    actor.first=true;pic(@"Eye");actor.first=false;
   }
   studio.start();studio.yaw=PI-studio.angle;lookLens=true;
   pic(@"Studio",true);studio.blur=0;pic(@"Sharp");studio.blur=1;
   if(i==17){
     assert(studio.framing==0&&lookLens);studio.blur=0;
     press(34);
     NSString *dest=[folder stringByAppendingPathComponent:@"Falls.png"];
     setenv("ZHUHAI_SAMPLE",dest.fileSystemRepresentation,1);
     studio.capture(studio.camera());unsetenv("ZHUHAI_SAMPLE");
     assert(W==1280&&H==720&&output.width==1280);press(34);
     press(6);assert(studio.framing==1);pic(@"Full",true);
     press(6);assert(studio.framing==2);pic(@"Half",true);
     press(6);assert(studio.framing==0);studio.blur=1;
     press(15);assert(studio.orbiting&&studio.pulling);
     for(int s=0;s<45;s++)studio.tick(1.f/30);
     auto close=studio.camera();press(15);assert(!studio.orbiting&&abs(studio.camera().fov-close.fov)<.001);
     P original=actor.pos;press(15);
     for(int s=0;s<242;s++){
       studio.tick(1.f/30);
       assert(posing==1&&hd(original,actor.pos)<.001f);
       if(s==31||s==119||s==241){
         frame([NSString stringWithFormat:@"Pull%d",s],true);
         if(s==31)assert([studio.focusText() isEqualToString:@"背景逐渐清晰"]);
         if(s==241)assert([studio.focusText() isEqualToString:@"全景清晰"]);
       }
     }
     press(8);assert(!posing&&hd(original,actor.pos)<.001f);
     actor.keys[13]=true;for(int s=0;s<18;s++)actor.step(1.f/30);
     actor.keys.reset();assert(hd(original,actor.pos)>.2f&&hd(original,actor.pos)<4);
     fprintf(stderr,"After reveal, C exited in place and walked %.2f m at waterfall PASS\n",hd(original,actor.pos));
     actor.teleport(17);press(8);studio.reveal();
     for(int s=0;s<242;s++)studio.tick(1.f/30);
     assert(!studio.orbiting&&abs(studio.d-4.92f)<.001f&&abs(studio.camera().fov-53.f)<.001f);
     press(15);studio.drag(14,3);assert(!studio.orbiting);
     fprintf(stderr,"8s portrait reveal R, stop, replay, drag PASS\n");
   }
   studio.stop();
 }
 press(46);frame(@"Map",true);assert(mapOpen);
 auto middle=[](NSRect r){return NSMakePoint(NSMidX(r),NSMidY(r));};
 auto labels=[&](){
   int n=0;
   for(int i=0;i<29;++i){
     if(!names[i].size.width)continue;
     n++;assert(targetAt(middle(names[i]))==i);
     for(int j=i+1;j<29;++j)assert(!NSIntersectsRect(names[i],names[j]));
   }
   return n;
 };
 int n=labels();fprintf(stderr,"Fit labels: %d / 21\n",n);assert(n==21);
 pickMap(middle(mapControl(2)));frame(@"Zoom",true);
 assert(broad.scale>fitMap*4&&hd(projectBack(mapCenter()),actor.pos)<.5f&&labels()>0);
 NSPoint q=NSMakePoint(319,427);
 P focus=projectBack(q);magnifyMap(1.5,q);assert(hd(projectBack(q),focus)<.1f);
 downMap=q;downRegion=broad;shiftedMap=false;dragMap(NSMakePoint(q.x+32,q.y-33));
 assert(shiftedMap&&hd(projectBack(NSMakePoint(q.x+32,q.y-33)),focus)<.1f);
 press(29);assert(broad.scale==fitMap);
 frame(@"Reset",true);assert(labels()==21);
 pickMap(middle(names[17]));assert(!mapOpen&&actor.route.goal==17&&hd(actor.pos,marks[13])<.1f);
 press(46);press(24);pickMap(middle(tpButton(17)));
 assert(!mapOpen&&hd(actor.pos,marks[17])<.1f&&broad.scale==fitMap);
 fprintf(stderr,"Map location, anchors, pan, labels, TP, help, I, Z and 4K PASS\n");
}}
