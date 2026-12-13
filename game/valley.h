// Forget-Worry Valley, based on the facade in J05_112. Width, pitch and height estimated.
void valleyEntry(P base,P d){
 P u=lateral(d),rock=C(0xb59e8a),tile=C(0x655f59),wood=C(0x593e32);
 clearGround(base,6.16);
 auto pitch=[&](P mid,float half,float rise,float depth){
   int rows=ceilf(half/.128);
   for(int s:{-1,1}){
     P span=u*(s*half)-Y*rise;
     P normal=unit(Y*half+u*(s*rise));
     box(mid+span*.5,span*.5,normal*.084,d*depth,tile,22);
     for(int k=0;k<rows;k++){
       P a=mid+span*(float(k)/rows)+normal*.077;
       bar(a-d*(depth+.074),a+d*depth,.047,tile*R(.86,1.3),22);
     }
     P verge=mid-d*(depth+.101);
     bar(verge,verge+span,.086,wood,23);
     for(int i=0;i<rows;i++){
       P tooth=verge+span*((i+.5)/rows)-Y*.117;
       box(tooth,unit(span)*.048,Y*.072,d*.067,rock,22);
     }
   }
   bar(mid-d*(depth+.22)+Y*.132,mid+d*(depth+.22)+Y*.132,.088,tile,22);
 };
 for(int side:{-1,1}){
   P foot=base+u*(side*3.23);
   for(int r=0;r<17;r++){
     P mid=foot+Y*(.269*r-.56);
     for(int j:{-1,1})box(mid+u*(j*.561),u*.56,Y*.133,d*.69,rock*R(.88,1.13),22);
   }
   for(float h:{.27f,.58f,3.54f,3.86f})box(foot+Y*h,u*1.183,Y*.087,d*.753,wood,23);
   for(int k:{-1,1}){
     P start=foot+u*(k*.616)-d*.741;
     bar(start+Y*.65,start+Y*3.5,.078,rock*.66,22);
     bar(start+Y*3.14,start-u*k*1.22+Y*2.88,.035,wood,23);
   }
   pitch(foot+Y*4.44,1.43,.46,.99);
   P post=base+u*(side*2.08);
   box(post+Y*2.55,u*.245,Y*2.83,d*.846,rock,22);
   for(int k=-1;k<=1;k++){
     P stalk=post+u*(.084*k)-d*.866;
     bar(stalk+Y*.47,stalk+Y*3.79,.043,C(0x254338),23);
     for(int j=0;j<9;j++)bar(stalk+Y*(.54+j*.364),stalk+Y*(.55+j*.364),.049,brass);
   }
 }
 for(int j=0;j<15;j++){
   float w=2.28f-.146f*j;
   box(base+Y*(4.82+j*.084),u*w,Y*.047,d*.736,rock*R(.9,1.08),22);
 }
 pitch(base+Y*6.37,2.73,1.08,1.163);
 pitch(base+Y*6.09-d*.236,2.79,1.441,1.291);
 box(base+Y*4.317,u*2.27,Y*.49,d*.837,wood,23);
 sign(base+Y*4.309-d*.931,u,1.24,30,2);
 for(int k:{-1,1}){
   P c=base+Y*4.302-d*.94+u*(1.638*k);
   for(int i=-1;i<=1;i++){
     bar(c+Y*(i*.27)-u*.3,c+Y*(i*.27)+u*.3,.023,rock);
     bar(c+u*(i*.29)-Y*.27,c+u*(i*.29)+Y*.27,.023,rock);
   }
   for(int s:{-1,1})bar(c-u*.29+Y*(.27*s),c+u*.29-Y*(.27*s),.021,rock);
 }
}
