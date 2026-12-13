bool showEvidence=false;int stamps=0;bool mapOpen=false,shotRequest=false,soundOn=true;
NSArray<AVAudioPlayer*> *ambience;
AVAudioPlayer *footstep,*chime,*motorHum;
void takePhoto(){
 NSBitmapImageRep *im=[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:W pixelsHigh:H bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:4*W bitsPerPixel:32];
 auto bytes=im.bitmapData;[output getBytes:bytes bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
 for(int i=0;i<W*H;i++)swap(bytes[i*4],bytes[i*4+2]);
 NSString *dirpath=[NSHomeDirectory() stringByAppendingPathComponent:@"Pictures/蜀南竹海"];
 [[NSFileManager defaultManager]createDirectoryAtPath:dirpath withIntermediateDirectories:YES attributes:nil error:nil];
 NSString *name=[NSString stringWithFormat:@"%@_%lld.png",title(closestMark(actor.pos)),(long long)(CFAbsoluteTimeGetCurrent()*1000)];
#ifdef TESTING
 if(getenv("ZHUHAI_SAMPLE")){
   NSString *path=[NSString stringWithUTF8String:getenv("ZHUHAI_SAMPLE")];
   if(![[im representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:path atomically:YES])abort();
   return;
 }
#endif
 BOOL ok=[[im representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:[dirpath stringByAppendingPathComponent:name] atomically:YES];
 notice(ok?@"已保存至「图片 / 蜀南竹海」":@"照片写入失败，请检查图片目录");
}
#include "studio.h"
NSColor *ink(float a=1){return [NSColor colorWithRed:.026 green:.108 blue:.095 alpha:a];}
NSColor *cream(){return [NSColor colorWithRed:1 green:.968 blue:.866 alpha:1];}
NSColor *amber(){return [NSColor colorWithRed:1 green:.803 blue:.48 alpha:1];}
void rect(float x,float y,float w,float h,float r,NSColor *color){[color setFill];[[NSBezierPath bezierPathWithRoundedRect:NSMakeRect(x,y,w,h) xRadius:r yRadius:r]fill];}
void label(NSString *str,float x,float y,float size,NSColor *color,bool center=false,bool serif=false){
 auto font=serif?[NSFont fontWithName:@"STSongti-SC-Bold" size:size]:[NSFont systemFontOfSize:size weight:NSFontWeightMedium];
 NSDictionary *a=@{NSFontAttributeName:font?:[NSFont systemFontOfSize:size],NSForegroundColorAttributeName:color};
 if(center)x-=[str sizeWithAttributes:a].width*.5;
 [str drawAtPoint:NSMakePoint(x,y) withAttributes:a];
}
NSImage *atlasBg;
Route hover;
void clearHover(){hover.cancel();}
Route &shown(){return mapOpen&&hover.goal>=0?hover:actor.route;}
NSColor *jade(){return [NSColor colorWithRed:.35 green:1 blue:.776 alpha:1];}
void stroke(NSBezierPath *path,NSColor *c,float width,bool dash=false){
 [c setStroke];path.lineWidth=width;path.lineCapStyle=NSLineCapStyleRound;
 if(dash){CGFloat pattern[]={4,4};[path setLineDash:pattern count:2 phase:0];}
 [path stroke];
}
struct Region{
 float x,y,scale;P origin;
 NSPoint pt(P p){return NSMakePoint(x+(p.x-origin.x)*scale,y-(p.z-origin.z)*scale);}
};
Region broad={44,604,782.f/15900,O};
#include "atlas.h"
double helpUntil=0;int helpMode=-1;
void paintRoutes(Region view,bool full){
 for(int i=0;i<ways.size();i++){
  Trail &w=ways[i];bool estimated=[waynames[i][3]intValue]==0;
  auto path=[NSBezierPath bezierPath];bool first=true;
  for(int n:w.nodes){
   NSPoint q=view.pt(pts[n]);if(first)[path moveToPoint:q];else [path lineToPoint:q];first=false;
  }
  stroke(path,estimated?amber():[cream() colorWithAlphaComponent:.83],full?1.69:w.kind==1?4:2.6,estimated);
 }
 auto liftline=[NSBezierPath bezierPath];[liftline moveToPoint:view.pt(lower)];[liftline lineToPoint:view.pt(upper)];
 stroke(liftline,[NSColor colorWithRed:.33 green:.816 blue:1 alpha:1],1.9,true);
 if(shown().goal>=0&&actor.mode!=3&&actor.mode!=1){
  auto path=[NSBezierPath bezierPath];[path moveToPoint:view.pt(actor.pos)];
  for(int j=shown().ptr;j<shown().path.size();j++)[path lineToPoint:view.pt(shown().path[j])];
  stroke(path,ink(.85),6);stroke(path,jade(),3.4);
  if(shown().motorRoute&&shown().trail.size()>1){
    auto walk=[NSBezierPath bezierPath];[walk moveToPoint:view.pt(shown().trail[0])];
    for(int i=1;i<shown().trail.size();i++)[walk lineToPoint:view.pt(shown().trail[i])];
    stroke(walk,ink(.8),5);stroke(walk,cream(),2.9,true);
    auto a=view.pt(shown().trail[0]);rect(a.x-6,a.y-6,12,12,3,amber());
  }
 }
 if(full)mapNames(view);
 for(int j=0;j<marks.size();j++){
  auto p=view.pt(marks[j]);bool dest=j==shown().goal;
  float r=dest?7:4;
  rect(p.x-r-1,p.y-r-1,r*2+2,r*2+2,r+1,ink());
  rect(p.x-r,p.y-r,r*2,r*2,r,dest?jade():cream());

 }
 if(actor.mode!=4&&len(suv.at)>.5&&(full||hd(actor.pos,suv.at)>14)){
   NSPoint q=view.pt(suv.at);
   rect(q.x-9,q.y-9,18,18,4,ink());label(@"P",q.x,q.y-8,13,jade(),true);
 }
 P forward=facing(actor.mode==4?actor.heading:actor.theta),right=lateral(forward);
 auto pin=[NSBezierPath bezierPath];auto mark=[&](float a,float b){return view.pt(actor.pos+(forward*a+right*b)/view.scale);};
 [pin moveToPoint:mark(11,0)];[pin lineToPoint:mark(-7,7)];[pin lineToPoint:mark(-4,0)];[pin lineToPoint:mark(-7,-7)];[pin closePath];
 stroke(pin,ink(),3);[amber() setFill];[pin fill];
}
NSRect tpButton(int i){return NSMakeRect(849+(i/15)*194+144,575-i%15*34,43,30);}
NSRect backToCar(){return NSMakeRect(1043,99,187,30);}
void fullMap(){
 rect(0,0,1280,720,0,ink(.984));
 label(@"蜀南竹海",44,642,34,cream(),false,true);
 label(@"游 览 路 线",217,651,15,amber());
 if(actor.mode==4&&shown().goal>=0){
   label([NSString stringWithFormat:@"公路 %@　·　停车后步行 %@",metres(shown().left),metres(shown().walkLeft)],358,651,16,jade());
 }else if(shown().goal>=0&&actor.mode==0){
   label([NSString stringWithFormat:@"沿路 %@　·　直线 %@　·　含推定 %@",metres(shown().left),metres(mapDistance(actor.pos,shown().goal==29?suv.at:marks[shown().goal])),metres(shown().est)],358,651,15,cream());
 }else label(actor.mode==4?@"选点后自己驾驶或按 X 巡航":@"点选目的地，按空格沿路行进",435,650,16,cream());
 label(@"滚轮缩放　拖动平移　点地名导航　TP 直达　M 返回",849,652,14,cream());
 [NSGraphicsContext saveGraphicsState];NSRectClip(mapBounds());
 NSPoint corner=broad.pt(Z*10400);
 [atlasBg drawInRect:NSMakeRect(corner.x,corner.y,15900*broad.scale,10400*broad.scale) fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:.67];
 paintRoutes(broad,true);
 [NSGraphicsContext restoreGraphicsState];mapButtons();
 rect(61,554,32,34,16,ink(.8));label(@"北",77,562,14,cream(),true);
 label(@"━━  公开路网",48,57,14,cream());label(@"┅┅  推定连接",183,57,14,amber());label(@"━━  当前路线",317,57,14,jade());
 label(actor.mode==4?@"黄色方块停车　白色虚线接步道　·　游戏示意":@"蓝虚线为索道　P 停车处　·　仅供游戏",486,57,13,cream());
 for(int i=0;i<marks.size();i++){
   int c=i/15,r=i%15;float x=849+c*194,y=575-r*34;
   bool dest=i==shown().goal;
   rect(x,y,187,30,5,dest?[jade() colorWithAlphaComponent:.18]:[cream() colorWithAlphaComponent:.044]);
   label([NSString stringWithFormat:@"%02d",i+1],x+10,y+7,12,dest?jade():amber());
   label(title(i),x+31,y+5,14,dest?jade():cream());
   if((stamps>>i)&1)rect(x+4,y+13,4,4,2,jade());
   NSRect box=tpButton(i);
   rect(box.origin.x+1,y+2,41,26,6,[jade() colorWithAlphaComponent:dest?.29:.134]);
   label(@"TP",x+165.5,y+6,14,jade(),true);

 }
 NSRect back=backToCar();
 rect(back.origin.x,back.origin.y,back.size.width,back.size.height,6,[amber() colorWithAlphaComponent:.15]);
 label(@"TP　回到车旁",1136,105,14,amber(),true);
 label([NSString stringWithFormat:@"足迹   %d  /  %lu",__builtin_popcount(stamps),sites.count],855,56,14,amber());
 label(@"删除键   清除路线",1093,56,14,cream());
 label(@"© OpenStreetMap contributors   ·   Contains modified Copernicus Sentinel data (2026)",46,19,10,[cream() colorWithAlphaComponent:.62]);
}
int targetAt(NSPoint p){
 int selection=-1;
 for(int i=0;i<sites.count;i++){
  if(NSPointInRect(p,NSMakeRect(849+(i/15)*194,575-i%15*34,187,30)))return i;
 }
 if(!NSPointInRect(p,mapBounds())||mapButtonAt(p)>=0)return -1;
 for(int i=0;i<sites.count;i++)if(NSPointInRect(p,names[i]))return i;
 float best=15;
 for(int i=0;i<marks.size();i++){
  NSPoint m=broad.pt(marks[i]);if(!NSPointInRect(m,mapBounds()))continue;float d=hypotf(m.x-p.x,m.y-p.y);if(d<best){best=d;selection=i;}
 }
 return selection;
}
void pickMap(NSPoint p){
 int button=mapButtonAt(p);if(button>=0){mapAction(button);return;}
 int selection=targetAt(p);
 if(NSPointInRect(p,backToCar())){actor.teleport(29);mapAction(3);mapOpen=false;clearHover();return;}
 if(selection>=0){
   if(NSPointInRect(p,tpButton(selection))){actor.teleport(selection);mapAction(3);}
   else actor.selectGoal(selection);
   mapOpen=false;clearHover();
 }
 if(p.x>1140&&p.y>633){mapOpen=false;clearHover();}
}
@interface Overlay:NSView
@end
@implementation Overlay
-(NSView*)hitTest:(NSPoint)p{return nil;}
-(void)drawRect:(NSRect)dirty{
 [NSGraphicsContext saveGraphicsState];
 NSAffineTransform *tf=[NSAffineTransform transform];[tf scaleXBy:self.bounds.size.width/1280 yBy:self.bounds.size.height/720];[tf concat];
 if(mapOpen)fullMap();
 else if(posing&&!actor.hide){
  if(studio.portrait){
    rect(0,0,437.5,720,0,ink(.73));rect(842.5,0,437.5,720,0,ink(.73));
    rect(437,0,1,720,0,cream());rect(842,0,1,720,0,cream());
  }
  rect(27,491,281,195,14,ink(.84));
  label(@"竹 海   /   旅 拍",50,647,15,amber());
  label([NSString stringWithFormat:@"%02d   %@",posing,[studio.labelPose() copy]],50,590,30,cream(),false,true);
  label([NSString stringWithFormat:@"%@   ·   %.1f 米     %@",studio.portrait?@"竖幅":@"横幅",studio.d,studio.lensText()],50,552,16,jade());
  label(studio.focusText(),50,518,15,cream());
  rect(954,222,299,464,14,ink(.84));
  int k=0;
  for(NSString *tip in @[[NSString stringWithFormat:@"空格    姿势    N    %@",@[@"自然",@"浅笑",@"微笑"][smileLevel]],@"Q  E     转身       V     看镜头",@"拖动     环绕       滚轮     推拉",@"W S     高低       A D     构图",@"L     镜头           K     景深",@"O     横竖幅        T     光线",@"H     隐藏提示     G     录竖屏",[NSString stringWithFormat:@"− / ＋   曝光     %+.2f EV",studio.ev*.25],studio.orbiting&&!studio.pulling?[NSString stringWithFormat:@"B     停止环绕     %.1f 秒",max(0.f,12-studio.elapsed)]:@"B     人像环绕     12 秒",studio.orbiting&&studio.pulling?[NSString stringWithFormat:@"R     停止拉远     %.1f 秒",max(0.f,8-studio.elapsed)]:@"R     拉远看景      8 秒",@"Z     风景 / 全身 / 半身",@"C     回到游玩"])
    label(tip,979,636-35*k++,16,cream());
  rect(954,40,299,62,12,ink(.9));label(@"P     保存 4K 照片",1104,59,19,amber(),true,true);
  if(until>CFAbsoluteTimeGetCurrent()){rect(26,42,383,48,11,ink(.9));label(msg,44,55,15,amber());}
 }
 else if(!actor.hide){
  float d;int i=closestMark(actor.pos,&d);Near road=nearRoad(actor.pos);
  if(actor.mode==4)road=asphaltNear(actor.pos);
  NSString *place=actor.mode==3?@"墨溪索道":actor.mode==1?title(actor.station):d<85?title(i):road.i>=0?waynames[edges[road.i].lane][0]:@"竹海山林";
  rect(28,608,235,85,11,ink(.72));
  rect(45,628,2,47,1,amber());
  label(@"蜀南竹海    /    山水行",58,657,12,amber());label(place,58,618,23,cream(),false,true);
  rect(1103,549,144,144,72,ink(.79));
  [NSGraphicsContext saveGraphicsState];[[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(1106,552,138,138)]addClip];
  float sc=actor.mode==2?clamp(71.f/(175+actor.altitude),.035f,.46f):actor.mode==3?.155:actor.mode==4?.44:.65;
  Region local={1175,621,sc,actor.pos};auto corner=local.pt(Z*10400);
  [atlasBg drawInRect:NSMakeRect(corner.x,corner.y,15900*sc,10400*sc) fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:.44];
  paintRoutes(local,false);[NSGraphicsContext restoreGraphicsState];
  stroke([NSBezierPath bezierPathWithOvalInRect:NSMakeRect(1106,552,138,138)],[amber()colorWithAlphaComponent:.62],1);
  rect(1166,678,18,18,9,ink());label(@"N",1175,680,11,cream(),true);
  if(actor.route.goal>=0&&actor.mode!=1&&actor.mode!=3){
    NSString *s=[NSString stringWithFormat:@"%@   %@   %@",actor.automatic?@"行进中":actor.route.left<.5?@"已到达":@"前往",title(actor.route.goal),metres(actor.route.left)];
    if(actor.mode==4)s=[NSString stringWithFormat:@"%@   %@   %@",actor.automatic?@"巡航":actor.route.left<.8?@"停车点":@"行车",title(actor.route.goal),metres(actor.route.left)];
    rect(28,562,285,36,8,ink(.72));label(s,44,570,15,jade());
    if(actor.mode==4&&actor.route.walkLeft>.9f){
       rect(28,520,224,33,8,ink(.72));label([NSString stringWithFormat:@"停车后步行  %@",metres(actor.route.walkLeft)],44,527,14,cream());
    }
  }
  if(actor.touring()){
    rect(28,519,285,35,8,ink(.72));
    NSString *state=actor.tourPaused?@"暂停":actor.dwell>0?@"驻足":@"游览";
    label([NSString stringWithFormat:@"全景%@   %02d / 21　·　Y 结束",state,min(21,actor.visited+(actor.dwell<=0))],44,527,15,amber());
  }
  if(actor.mode==3){
    float meters=mapDistance(lower,upper)*(actor.railDir>0?1-ridePosition:ridePosition);
    rect(28,562,264,36,8,ink(.72));
    label([NSString stringWithFormat:@"至%@　水平 %@",actor.railDir>0?@"上站":@"下站",metres(meters)],44,570,15,jade());
  }
  if(showEvidence){
    static NSDictionary *evidence=jsonFile(@"evidence.json");
    NSString *name=road.i>=0?waynames[edges[road.i].lane][0]:nil;
    NSArray *reading=name?evidence[name]:nil;
    static NSDictionary *segments=jsonFile(@"sections.json");
    NSArray *seg=road.i<0?nil:segments[[NSString stringWithFormat:@"%d_%d",edges[road.i].a,edges[road.i].b]];
    rect(28,seg?261:388,351,seg?244:117,11,ink(.86));
    if(seg){
     label(seg[0],45,369,15,amber());
     label(seg[1],45,345,13,cream());
     label(seg[2],45,322,13,cream());
     if(seg.count>3)label(seg[3],45,299,13,cream());
     label(@"导航比对与公开散点均不能证实现场通行",45,276,13,jade());
    }
    label(@"路段核对     /     2026.12.13        J 收起",45,478,12,amber());
    label(name?:@"附近无路段",45,450,18,cream(),false,true);
    label(reading?reading[0]:name?@"公开线形 · 未列入 20 段推定线":@"请靠近地图中的金色虚线路段",45,425,14,jade());
    label(reading?reading[1]:@"仅供场景比对，不能用作现场导航",45,400,13,cream());
  }
  if(actor.mode==4){
    float kph=abs(suv.vel)*3.6;
    rect(1021,91,231,96,12,ink(.81));
    label([NSString stringWithFormat:@"%02d",int(round(kph))],1038,117,36,cream(),false,true);
    label(@"km/h",1104,127,13,cream());
    label(suv.turning()?@"掉头":suv.braking?@"制动":actor.automatic?@"巡航":suv.vel<-.08?@"倒车":suv.vel>.08?@"前进":@"驻车",1182,132,17,amber());
    label([NSString stringWithFormat:@"本次行驶   %@",metres(suv.trip)],1039,100,12,jade());
    rect(1039,169,196,3,1,ink(.7));rect(1039,169,max(2.f,kph*2.65f),3,1,jade());
    if(actor.route.goal>=0&&actor.route.left>1){
      P to=actor.route.look(actor.pos,min(42.f,12.f+abs(suv.vel)*1.95f))-actor.pos;
      float delta=remainderf(angle(to)-actor.heading,tau);
      NSString *direction=abs(delta)>1.94?@"停车按 U 掉头":abs(delta)<.134?@"↑　沿路直行":delta>0?@"↗　向右行驶":@"↖　向左行驶";
      rect(551,641,178,42,10,ink(.78));label(direction,640,652,16,jade(),true);
    }
  }else if(until<=CFAbsoluteTimeGetCurrent()&&!actor.mode&&!actor.stage&&!actor.touring()&&!actor.automatic&&hd(actor.pos,suv.at)<35){
    NSString *guide=actor.byCar()?@"E　上车　·　自驾进山":[NSString stringWithFormat:@"步行至车旁按 E 上车　 %.0f 米",hd(actor.pos,suv.at)];
    rect(28,85,296,44,10,ink(.82));label(guide,176,96,17,jade(),true);
  }
  int site=actor.nearby();
  NSString *tip=actor.stage?@"正在通过站台":actor.mode==3?@"拖动环视     V 厢内外     Shift 加速     到站自动下车":actor.mode==1?actor.returning?@"沿划行轨迹返回码头":@"W S 划行     A D 转向     E 返回码头     Shift 加速":actor.mode==2?@"WASD 飞行     E / Q 升降     Shift 加速     X 巡航     F 落地":actor.atLoop()?@"E 沿栈道环游一圈     F 升空看全貌     M 地图":site>=0?(site==5||site==22?@"E 搭乘墨溪索道     M 地图     V 视角     F 飞行":@"E 搭乘竹筏     M 地图     V 视角     F 飞行"):actor.automatic?@"空格 暂停     WASD 接手     按住 Shift 加速 / X 快行     拖动环视":@"WASD 移动    拖动环视    Shift 跑    空格 循路    M 地图    F 飞行    V 视角";
  if(actor.mode==4)tip=@"W 加速    S 刹车 / 倒车    A D 转向    空格 制动    Shift 加速    E 下车";
  else if(actor.byCar())tip=@"E 上车     WASD 步行     M 选目的地     C 旅拍";
  else if(!actor.mode&&!actor.automatic&&!actor.stage&&site<0&&!actor.atLoop())tip=@"WASD 步行     空格 循路     Q 返回车旁     M 地图/TP     F 飞行     V 视角";
  if(actor.touring())tip=actor.tourPaused?@"空格 继续全景游览     Y 结束     拖动环视":@"空格 暂停     WASD 接手     按住 X 快行     Y 结束全景游览";
  double now=CFAbsoluteTimeGetCurrent();
  if(helpMode!=actor.mode){helpMode=actor.mode;helpUntil=now+8;}
  if(now<helpUntil||actor.mode==1||actor.mode==3||actor.touring()||(!actor.mode&&(site>=0||actor.atLoop()))){
  rect(27,25,614,41,10,ink(.74));label(tip,334,36,15,cream(),true);
  rect(758,25,492,41,10,ink(.74));label(actor.mode==4?@"M 地图/TP   X 巡航   U 掉头   V 视角   H 隐藏   G 录制":@"C 摆拍   R 换装   Y 连游   J 核对   T 天气   H 隐藏   P 照片   G 录",1004,36,15,cream(),true);
  }else{
    rect(28,25,244,36,9,ink(.72));
    label(@"Tab 操作    M 地图 / TP    H 隐藏",150,34,14,cream(),true);
  }
  if(until>now){
    rect(28,86,494,43,10,ink(.82));label(msg,275,97,16,amber(),true);
  }
 }
 if(movie.active){rect(534,650,212,37,18,ink(.76));rect(551,663,10,10,5,[NSColor systemRedColor]);label([NSString stringWithFormat:@"REC  %02lld:%02lld    G 停止",movie.frame/1800,movie.frame/30%60],649,658,15,cream(),true);}
 [NSGraphicsContext restoreGraphicsState];
}
@end
static NSWindow *gameWindow;
@interface Game:MTKView<MTKViewDelegate,NSWindowDelegate,NSApplicationDelegate>
@property(nonatomic,strong) Overlay *hud;
@end
@implementation Game
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)applicationShouldHandleReopen:(NSApplication*)app hasVisibleWindows:(BOOL)visible{
 if(gameWindow.miniaturized)[gameWindow deminiaturize:nil];
 [gameWindow makeKeyAndOrderFront:nil];[gameWindow makeFirstResponder:self];return YES;
}
-(NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication*)sender{
 movie.finish(false);movie.wait();return NSTerminateNow;
}
-(void)windowWillClose:(NSNotification*)n{movie.finish(false);movie.wait();[NSApp terminate:nil];}
-(void)windowDidResignKey:(NSNotification*)n{draggingMap=false;actor.keys.reset();actor.fast=false;
 if(actor.mode==4){motorHum.volume=0;actor.automatic=false;suv.vel=0;suv.turnT=-1;}}
-(void)keyDown:(NSEvent*)e{
 if(e.isARepeat)return;
 int c=e.keyCode;
 if(c==12&&(e.modifierFlags&NSEventModifierFlagCommand)){[self.window performClose:nil];return;}
 if(!mapOpen&&c==34){
   bool lite=W>=1920;
   resizeFrame(lite?1280:1920,lite?720:1080);self.drawableSize=CGSizeMake(W,H);
   notice(lite?@"流畅预览　720p　·　照片与录像分辨率不变":@"高清预览　1080p");return;
 }
 if(!mapOpen&&(c==8||(posing&&c==53))){
   if(posing)studio.stop();
   else if(actor.mode==0&&!actor.stage){actor.hide=false;studio.start();}
   else notice(@"请落地或离开载具后摆拍");
   return;
 }
 if(posing){
   if(c==6){studio.compose((studio.framing+1)%3);return;}
   if(c==15){if(studio.orbiting&&studio.pulling)studio.orbiting=false;else studio.reveal();return;}
   if(c==11){if(studio.orbiting&&!studio.pulling)studio.orbiting=false;else studio.beginOrbit();return;}
   if(c==49||c==9||c==12||c==14||c==13||c==1||c==0||c==2||(c>=123&&c<=126))studio.orbiting=false;
   if(c==49){posing=posing%8+1;lookLens=posing==7||posing==8;}
   if(c==45)smileLevel=(smileLevel+1)%3;
   if(c==9){studio.yaw=PI-studio.angle;studio.pan=0;lookLens=true;}
   if(c==27)studio.ev=max(-6,studio.ev-1);
   if(c==24)studio.ev=min(5,studio.ev+1);
   if(c==31)studio.portrait=!studio.portrait;
   if(c==37||c==40)studio.orbiting=studio.pulling=false;
   if(c==37)studio.lens=(studio.lens+1)%3;
   if(c==40)studio.blur=(studio.blur+1)%3;
   if(c==17)sunlight=(sunlight+1)%4;
   if(c==35)shotRequest=true;
   if(c==5)recordMovie();
   if(c==4)actor.hide=!actor.hide;
   if(c<256)actor.keys[c]=true;
   return;
 }
 if(c==46||c==53&&mapOpen){if(motorHum)motorHum.volume=0;clearHover();draggingMap=false;mapOpen=!mapOpen;actor.keys.reset();[self.hud setNeedsDisplay:YES];return;}
 if(mapOpen){
  if(c==27||c==24||c==49||c==29){
    mapAction(c==27?0:c==24?1:c==49?2:3);[self.hud setNeedsDisplay:YES];
  }
  if(c==51||c==117){clearHover();actor.route.cancel();actor.endTour();actor.loopTour=actor.automatic=false;}
  return;
 }
 if(c==48){helpUntil=CFAbsoluteTimeGetCurrent()+9;actor.hide=false;return;}
 if(c==53){if(actor.touring()){if(actor.tourPaused)actor.tour();else actor.pauseTour();return;}if(actor.automatic){actor.automatic=false;return;}[self.window performClose:nil];return;}
 if(c<256)actor.keys[c]=true;
 if(c==15){modern=!modern;notice(modern?@"山行客":@"斗笠客");}
 if(c==38)showEvidence=!showEvidence;
 if(c==32&&actor.mode==4)actor.turnCar();
 if(c==7&&actor.mode==4)actor.drive();
 if(c==12&&actor.mode==0)actor.findCar();
 if(c==49)actor.follow();
 if(c==16)actor.tour();
 if(c==14&&actor.mode!=2)actor.use();
 if(c==3)actor.fly();
 if(c==9){actor.seatBlend=0;actor.first=!actor.first;if(actor.mode==4){actor.theta=actor.heading;actor.pitch=.166;actor.wait=0;}}
 if(c==4)actor.hide=!actor.hide;
 if(c==17){sunlight=(sunlight+1)%4;notice(@[@"晨光",@"夕照",@"晴日",@"雨雾"][sunlight]);}
 if(c==35)shotRequest=true;
 if(c==5)recordMovie();
 if(c==11){soundOn=!soundOn;notice(soundOn?@"环境声已打开":@"已静音");}
}
-(void)flagsChanged:(NSEvent*)e{actor.fast=e.modifierFlags&NSEventModifierFlagShift;}
-(void)keyUp:(NSEvent*)e{if(e.keyCode<256)actor.keys[e.keyCode]=false;}
-(NSPoint)mapPoint:(NSEvent*)e{
 auto p=[self convertPoint:e.locationInWindow fromView:nil];
 return NSMakePoint(p.x*1280/self.bounds.size.width,p.y*720/self.bounds.size.height);
}
-(void)mouseDragged:(NSEvent*)e{
 if(mapOpen){
  if(draggingMap){dragMap([self mapPoint:e]);[self.hud setNeedsDisplay:YES];}
 }else if(posing)studio.drag(e.deltaX,e.deltaY);
 else actor.turn(e.deltaX*.005,e.deltaY*.004);
}
-(void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
-(void)scrollWheel:(NSEvent*)e{
 if(mapOpen){
  auto p=[self mapPoint:e];if(!NSPointInRect(p,mapBounds())||draggingMap)return;
  float delta=e.scrollingDeltaY*(e.hasPreciseScrollingDeltas?.009f:.17f);
  magnifyMap(expf(clamp(delta,-.45f,.45f)),p);[self.hud setNeedsDisplay:YES];
 }else if(posing)studio.zoom(e.scrollingDeltaY);
 else actor.zoom=clamp(actor.zoom*expf(-e.scrollingDeltaY*.009),.58f,2.88f);
}
-(void)magnifyWithEvent:(NSEvent*)e{
 if(!mapOpen||draggingMap)return;
 magnifyMap(expf(e.magnification),[self mapPoint:e]);[self.hud setNeedsDisplay:YES];
}
-(void)mouseMoved:(NSEvent*)e{
 if(!mapOpen||draggingMap)return;
 int i=targetAt([self mapPoint:e]);
 if(i!=hover.goal){
   if(i>=0)actor.updateGoal(hover,i);else clearHover();
   [self.hud setNeedsDisplay:YES];
 }
}
-(void)mouseDown:(NSEvent*)e{
 NSPoint p=[self mapPoint:e];
 if(mapOpen){
  if(NSPointInRect(p,mapBounds())&&mapButtonAt(p)<0){
   downRegion=broad;downMap=p;draggingMap=true;shiftedMap=false;return;
  }
  pickMap(p);
 }else if(!posing&&hypotf(p.x-1175,p.y-621)<71&&!actor.hide){
    motorHum.volume=0;clearHover();mapOpen=true;actor.keys.reset();
 }
 [self.hud setNeedsDisplay:YES];
}
-(void)mouseUp:(NSEvent*)e{
 if(mapOpen&&draggingMap){
   if(!shiftedMap)pickMap(downMap);
   [self.hud setNeedsDisplay:YES];
 }
 draggingMap=false;
}
-(void)mtkView:(MTKView*)v drawableSizeWillChange:(CGSize)newSize{}
-(void)drawInMTKView:(MTKView*)v{
 @autoreleasepool{
 static double last=0,refresh=0;double now=CACurrentMediaTime();float dt=min(.064,now-last);last=now;
 if(now-refresh>.049){[self.hud setNeedsDisplay:YES];refresh=now;}
 if(!self.window.isVisible||!(self.window.occlusionState&NSWindowOcclusionStateVisible))return;
 if(mapOpen||(!self.window.isKeyWindow&&actor.mode==4))return;
 float phase=actor.phase;
 if(posing)studio.tick(dt);else actor.step(dt);
 float distance;int i=closestMark(actor.pos,&distance);
 if(soundOn&&actor.mode==0&&int(phase*2)!=int(actor.phase*2)){footstep.currentTime=0;[footstep play];}
 if(actor.mode==0&&distance<9&&!(stamps>>i&1)){
  stamps|=1<<i;[NSUserDefaults.standardUserDefaults setInteger:stamps forKey:@"visits"];
  if(soundOn&&actor.clock>1)[chime play];
 }
 if(motorHum){
   float speed=abs(suv.vel);
   motorHum.rate=.8f+min(.98f,speed*.053f);
   motorHum.volume=mix(motorHum.volume,soundOn&&actor.mode==4?(actor.first?.28f:.19f)+min(.21f,speed*.013f):0.f,min(1.f,dt*9.f));
 }
 int zone=actor.mode==4?0:actor.mode>=2?2:actor.mode==1||coast(actor.pos)<45?1:distance<139&&(i==16||i==17||i==3)?3:0;
 for(int k=0;k<ambience.count;k++){
  AVAudioPlayer *a=ambience[k];float target=soundOn&&zone==k?.60:0;
  a.volume=mix(a.volume,target,min(1.f,dt*3.5f));
 }
 Shot cam=posing?studio.camera():actor.camera();movie.tick(cam,actor.clock);
 if(shotRequest){if(posing||W<1920)studio.capture(cam,!posing);else{render(cam,actor.clock);takePhoto();}shotRequest=false;}
 auto dr=self.currentDrawable;if(dr)render(cam,actor.clock,dr);
 }
}
@end
AVAudioPlayer *sound(NSString *name){
 auto a=[[AVAudioPlayer alloc]initWithContentsOfURL:[NSURL fileURLWithPath:[NSString stringWithFormat:@"assets/%@.wav",name]] error:nil];a.numberOfLoops=-1;[a prepareToPlay];return a;
}
int play(){
 chdir([NSBundle.mainBundle.resourcePath fileSystemRepresentation]);
 [NSApplication sharedApplication];[NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
 startup(1920,1080);actor.init();
 atlasBg=[[NSImage alloc]initWithContentsOfFile:@"assets/sat.png"];
 ambience=@[sound(@"forest"),sound(@"water"),sound(@"mount"),sound(@"brook")];
 for(AVAudioPlayer *a in ambience){a.volume=0;[a play];}
 motorHum=sound(@"engine");motorHum.enableRate=YES;motorHum.volume=0;[motorHum play];
 footstep=sound(@"step");chime=sound(@"chime");footstep.numberOfLoops=chime.numberOfLoops=0;
 stamps=[[NSUserDefaults standardUserDefaults]integerForKey:@"visits"];
 float w=min(1280.,NSScreen.mainScreen.visibleFrame.size.width*.92);w=min(double(w),NSScreen.mainScreen.visibleFrame.size.height*1.57);
 NSRect bounds=NSMakeRect(0,0,w,w*9/16);
 NSWindow *window=[[NSWindow alloc]initWithContentRect:bounds styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable|NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO];
 window.title=@"蜀南竹海  ·  山水行      M 地图 / TP    E 互动    C 旅拍    Tab 操作    H 净屏    I 画质";
 window.acceptsMouseMovedEvents=YES;window.releasedWhenClosed=NO;window.contentAspectRatio=NSMakeSize(16,9);window.contentMinSize=NSMakeSize(832,468);
 Game *view=[[Game alloc]initWithFrame:bounds device:dev];view.autoResizeDrawable=NO;view.drawableSize=CGSizeMake(W,H);view.delegate=view;view.preferredFramesPerSecond=60;
 view.hud=[[Overlay alloc]initWithFrame:bounds];view.hud.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;[view addSubview:view.hud];
 gameWindow=window;NSApp.delegate=view;window.contentView=view;window.delegate=view;[window center];[window makeKeyAndOrderFront:nil];[window makeFirstResponder:view];[NSApp activateIgnoringOtherApps:YES];
 // Optional local build diagnostic. Does not send input or change game progress.
 if(getenv("ZHUHAI_VERIFY_STARTUP")){
  dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC),dispatch_get_main_queue(),^{
   fprintf(stderr,"visible=%d, occlusion=%lu, game view ready=%d, size=%g x %g, drawables=%g x %g, sites=%lu, audio=%ld\n",
       int(gameWindow.visible),(unsigned long)gameWindow.occlusionState,int(gameWindow.contentView==view),view.bounds.size.width,view.bounds.size.height,view.drawableSize.width,view.drawableSize.height,(unsigned long)sites.count,(long)ambience.count);
   render(actor.camera(),actor.clock);
   bool ready=motorHum&&motorHum.duration>4&&actor.mode==0&&hd(suv.at,actor.pos)<6.5&&hd(actor.pos,marks[0])<19;
   fprintf(stderr,"West gate on foot, motor sound and parked car ready=%d\n",int(ready));
   exit(ready&&gameWindow.visible&&gameWindow.contentView==view&&sites.count==29&&ambience.count==4?0:21);
  });
 }
 [NSApp run];return 0;
}
