// North-up map. Projection and hit testing share the same transform.
constexpr float fitMap=782.f/15900;
NSRect mapBounds(){return NSMakeRect(44,604-10400*fitMap,782,10400*fitMap);}
NSPoint mapCenter(){return NSMakePoint(NSMidX(mapBounds()),NSMidY(mapBounds()));}
NSRect mapControl(int i){return NSMakeRect(594+i*56,559,53,33);}
NSPoint downMap;Region downRegion;
bool draggingMap=false,shiftedMap=false;
NSRect names[29];
void reposition(P origin,float scale){
 broad.scale=clamp(scale,fitMap,fitMap*12);
 broad.origin.x=clamp(origin.x,0.f,max(0.f,15900-782/broad.scale));
 broad.origin.z=clamp(origin.z,0.f,max(0.f,10400-10400*fitMap/broad.scale));
 for(auto &r:names)r=NSZeroRect;
 clearHover();
}
P projectBack(NSPoint point){
 return broad.origin+X*((point.x-broad.x)/broad.scale)+Z*((broad.y-point.y)/broad.scale);
}
void magnifyMap(float multiplier,NSPoint anchor){
 if(!NSPointInRect(anchor,mapBounds()))anchor=mapCenter();
 float scale=clamp(broad.scale*multiplier,fitMap,fitMap*12);
 P world=projectBack(anchor);
 reposition(world-(world-broad.origin)*(broad.scale/scale),scale);
}
void mapAction(int k){
 if(k==0||k==1)magnifyMap(k==0?.62f:1.62f,mapCenter());
 if(k==2){
    float sc=max(fitMap*4.5f,broad.scale);
    reposition(actor.pos-X*(391.f/sc)-Z*(5200.f*fitMap/sc),sc);
 }
 if(k==3)reposition(O,fitMap);
}
int mapButtonAt(NSPoint p){
 for(int i=0;i<4;i++)if(NSPointInRect(p,mapControl(i)))return i;
 return -1;
}
void dragMap(NSPoint p){
 float dx=p.x-downMap.x,dy=p.y-downMap.y;
 if(!shiftedMap&&hypotf(dx,dy)<3)return;
 shiftedMap=true;
 reposition(downRegion.origin-X*(dx/downRegion.scale)+Z*(dy/downRegion.scale),downRegion.scale);
}
void mapNames(Region view){
 NSRect frame=NSInsetRect(mapBounds(),3,3);
 vector<NSRect> busy;
 auto avoid=[&](NSPoint p,float r){busy.push_back(NSMakeRect(p.x-r,p.y-r,2*r,2*r));};
 busy.push_back(NSMakeRect(590,553,237,50));busy.push_back(NSMakeRect(55,547,51,48));
 busy.push_back(NSMakeRect(48,96,175,35));
 for(P p:marks)avoid(view.pt(p),8);
 avoid(view.pt(actor.pos),15);avoid(view.pt(suv.at),12);
 for(auto &r:names)r=NSZeroRect;
 // Reserve all dots first, then use an outside label and short leader for clusters.
 for(int i:{0,3,13,6,9,12,17,5,20,19,18,16,1,2,7,8,4,10,11,14,15,21,22,23,24,25,26,27,28}){
   auto p=view.pt(marks[i]);
   if(!NSPointInRect(p,frame)||(i>20&&view.scale<fitMap*1.35))continue;
   NSString *n=i==1&&view.scale<fitMap*2?@"永江":title(i);
   float w=15+13.5*n.length,h=21;
   NSRect candidate=NSZeroRect;
   for(int ring=0;ring<5&&candidate.size.width==0;ring++){
     for(int k:{0,4,1,7,3,5,2,6}){
       float a=k*PI*.25f;
       float dx=sinf(a)*(w*.5f+14+ring*13),dy=cosf(a)*(h*.5f+15+ring*15);
       NSRect b=NSMakeRect(round(p.x+dx-w*.5),round(p.y+dy-h*.5),w,h);
       if(!NSContainsRect(frame,b))continue;
       bool fits=true;
       for(NSRect other:busy)if(NSIntersectsRect(NSInsetRect(b,-2,-2),other)){fits=false;break;}
       if(fits){candidate=b;break;}
     }
   }
   if(!candidate.size.width)continue;
   names[i]=candidate;busy.push_back(candidate);
 }
 for(int i=0;i<29;i++)if(names[i].size.width){
    auto r=names[i];auto leader=[NSBezierPath bezierPath];
    [leader moveToPoint:view.pt(marks[i])];[leader lineToPoint:NSMakePoint(NSMidX(r),NSMidY(r))];
    stroke(leader,[cream() colorWithAlphaComponent:.56],.95);
 }
 for(int i=0;i<29;i++)if(names[i].size.width){
   NSRect r=names[i];bool active=i==shown().goal;
   NSString *n=i==1&&view.scale<fitMap*2?@"永江":title(i);
   rect(r.origin.x,r.origin.y,r.size.width,21,5,active?jade():ink(.89));
   label(n,NSMidX(r),r.origin.y+2,13,active?ink():cream(),true);
 }
}
void mapButtons(){
 for(int i=0;i<4;i++){
   NSRect r=mapControl(i);
   rect(r.origin.x,r.origin.y,53,33,7,ink(.92));
   label(@[@"−",@"+",@"定位",@"全图"][i],NSMidX(r),r.origin.y+(i<2?3:7),i<2?21:14,i<2?cream():jade(),true);
 }
 float dist=1000;
 for(float m:{1000.f,500.f,200.f,100.f})if(m*broad.scale<90){dist=m;break;}
 float pixels=dist*broad.scale;
 rect(55,101,pixels+81,25,5,ink(.84));
 rect(65,113,pixels,1.7,.3,cream());
 for(float x:{65.f,65.f+pixels})rect(x,111,1.5,6,.5,cream());
 label(metres(dist),74+pixels,105,12,cream());
}
