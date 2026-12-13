// Chinese placards use the system font, with an independent atlas per game.
Tex inscriptions;
void lettering(){
 const int w=640,h=128,count=35;
 NSBitmapImageRep *im=[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:w pixelsHigh:h*count bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:w*4 bitsPerPixel:32];
 [NSGraphicsContext saveGraphicsState];
 NSGraphicsContext.currentContext=[NSGraphicsContext graphicsContextWithBitmapImageRep:im];
 [[NSColor blackColor]setFill];NSRectFill(NSMakeRect(0,0,w,h*count));
 for(int i=0;i<count;i++){
   if(i>=sites.count&&i<29)continue;
   NSString *s=i==34?@"一路平安":i==33?@"欢迎光临":i==32?@"竹海·001":i==31?@"蜀 南 竹 海":i==30?@"谷 忧 忘":i==29?@"飞 腾 龙 九":i==13?@"寺 吟 龙":i==6?@"楼 海 观":title(i);float size=min(103.,564./s.length);
   auto ft=[NSFont fontWithName:@"STSongti-SC-Bold" size:size]?:[NSFont boldSystemFontOfSize:size];
   if(i>=32)ft=[NSFont boldSystemFontOfSize:104];
   NSDictionary *attrs=@{NSFontAttributeName:ft,NSForegroundColorAttributeName:[NSColor whiteColor],NSKernAttributeName:@6};
   NSSize dims=[s sizeWithAttributes:attrs];
   [s drawAtPoint:NSMakePoint((w-dims.width)*.5,h*(count-i-.5)-dims.height*.48) withAttributes:attrs];
 }
 [NSGraphicsContext restoreGraphicsState];
 inscriptions=makeTex(w,h*count,MTLPixelFormatRGBA8Unorm,true);
 [inscriptions replaceRegion:MTLRegionMake2D(0,0,w,h*count) mipmapLevel:0 withBytes:im.bitmapData bytesPerRow:w*4];
}
void sign(P p,P right,float w,int i,int decor=0){
 P f=lateral(right);float h=w*.236;
 box(p,right*w,Y*h,f*.062,decor==1?C(0xe4ddca):C(0x262b25));
 for(int k:{1,-1}){
  P mid=p+f*.069*k,u=right*k*w*.985,v=Y*h*.98;
  quad(mid-u+v,mid+u+v,mid+u-v,mid-u-v,P{float(i),float(decor),0},19,f*k);
  bar(mid-u+v,mid+u+v,.023,brass);
  bar(mid-u-v,mid+u-v,.023,brass);
 }
}
void entry(P p,P side,int i){
 P f=lateral(side);bool temple=i==13;
 P wall=temple?C(0xe7d9bb):C(0x946335);
 for(int k:{-1,1}){
   P foot=p+side*k*4.08;
   box(foot+Y*1.72,side*1.18,Y*3.93,f*.96,wall);
   for(int s:{1,-1}){
    P face=foot+f*1.03*s;
    for(int j:{-1,1})bar(face+side*j*1.136-Y*1.6,face+side*j*1.136+Y*6.37,.104,cedar);
    if(temple){
      for(int l=0;l<4;l++){
        P mid=face+Y*(1.24+l*1.16);
        box(mid,side*.88,Y*.424,f*.031,C(0x79a397));
        for(int d:{-1,1})for(int g:{-1,1})
          bar(mid+side*d*.56+f*.055*s,mid+Y*g*.34+f*.055*s,.045,plaster);
      }
    }else{
      for(int t=-14;t<=14;t++){
        P a=face+side*(t*.076)+Y*.25;
        bar(a,a+Y*5.13,.041,wall*R(.7,1.08),1);
      }
      P b=face+f*s*.079+Y*1.68;
      box(b,side*.61,Y*.91,f*.052,charcoal);
      for(int t=-4;t<=4;t++)bar(b+side*t*.13+f*s*.062-Y*.91,b+side*t*.13+Y*.91+f*s*.062,.031,cedar);
    }
   }
   P q=foot+side*k*4.74;
   bar(q-Y*4,q+Y*4.27,.25,cedar);
   if(!temple){
     box(foot+side*k*3+Y*.72,side*1.95,Y*3.1,f*.96,wall);
     for(int s:{1,-1})for(int g=0;g<49;g++){
       P a=foot+side*k*(1.17+.079*g)+f*s;
       bar(a-Y*2.6,a+Y*4.05,.043,wall*R(.7,1.08),1);
     }
   }
   roof(foot+side*k*2.7+Y*4.18,side,3.54,2.1,1.7);
   roof(foot+side*k*.92+Y*5.69,side,2.33,1.9,1.26);
 }
 box(p+Y*5.71,side*3.45,Y*1.24,f*.93,wall);
 for(float h:{4.48f,6.12f,6.86f})bar(p-side*4.27+Y*h,p+side*4.27+Y*h,.154,cedar);
 for(int k:{-1,1})sign(p+Y*5.34+f*k*1.14,side,2.86,i,temple?1:2);
 roof(p+Y*6.87,side,4.76,2.74,2.12);clearGround(p,11.38);
}
