#define TESTING
#include "main.mm"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];startup(1280,720);
 for(int k:{7,6,0,12,10,3,14,17,5,16,19,4,8,2,1}){
 @autoreleasepool{
 P p=marks[k];P fw=k==7?-Z:k==6?-X:k==12?X:dirAt(k);
 if(k==0||k==5||k==3||k==17)fw=-fw;
 Shot a;a.man=on(p-fw*(k==7?12.f:14.f));a.target=a.man+Y*1.36+fw*.55;a.eye=a.man+Y*1.89-fw*4.06;a.yaw=-angle(fw);a.eye.y=max(elev(a.eye)+.55f,a.eye.y);
 if(k==6||k==4){a.eye=p+Y*27+dir(1.81)*44;a.target=p-X*12+Y*15;a.mode=2;a.fov=46;}
 if(k==12){a.man=moored[0]+Y*.03;a.eye=a.man-Z*6+Y*2.3;a.target=a.man+Z*3+Y*.72;a.mode=1;a.yaw=PI;}
 double t=CFAbsoluteTimeGetCurrent();render(a,3.f);double g=CFAbsoluteTimeGetCurrent();for(int i=0;i<4;i++)render(a,3+i*.02);
 fprintf(stderr,"%d %s cold %.0fms warm %.1fms (%ld batches)\n",k,title(k).UTF8String,(g-t)*1e3,(CFAbsoluteTimeGetCurrent()-g)*250,batches.size());
 vector<unsigned char> v(W*H*4);[output getBytes:v.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];fwrite(v.data(),1,v.size(),stdout);
 }}
}}
