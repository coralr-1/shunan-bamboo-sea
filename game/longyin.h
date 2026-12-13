// Painted gateway, flights and carved ramp after J03_988, W71_073 and W74_086.
// Architectural dimensions are inferred from the photographed proportions.
void longyin(P origin,P u){
 P d=-lateral(u);
 P blue=C(0x14458c),teal=C(0x26837f),crimson=C(0x932e22),gold=C(0xe4b651),chalk=C(0xc5c5b5),grey=C(0x85857b);
 P p=origin+d*14.91f+u*1.52f+Y*4.7808f;
 clearGround(p,13.4);clearGround(origin,9.2);
 for(int i=0;i<32;i++){
   float h=(i+1)*.1494f;
   P a=origin+u*1.52+d*(1.73+.36*i)+Y*(h-.096);
   box(a,u*8.46,Y*.096,d*.183,grey*R(.87,1.19),22);
   for(int k=-3;k<=3;k++)bar(a+Y*.096+u*(k*2.37+.27*(i%2))-d*.18,a+Y*.096+u*(k*2.37+.27*(i%2))+d*.18,.005,grey*.56);
   if(i%5==1){
     const int colors[]={0xc52517,0xc58223,0x346490,0xbbb531,0xb54569};
     for(int s:{-1,1}){
       P base=a+u*(8.56*s),top=base+Y*(2.44f+.22f*cosf(.8*i+s));
       tube(base-Y*.45,top+Y*.24,.021,.014,C(0x73684a),6);
       auto fly=[&](float t,float v){
         return top+d*(.72*t)+u*(s*t*(.14f+.071f*sinf(t*8+v+i))) -Y*(.18*t*t+.37*v*(1-t*t));
       };
       for(int n=0;n<9;n++){
         float t=n*.11f,b=t+.11f;
         quad(fly(t,0),fly(b,0),fly(b,1),fly(t,1),C(colors[(i/5+2+s)%5])*(.84f+.18f*cosf(n+i)),4,u);
       }
     }
   }
   if(i%2==0){
    for(float side:{-1.f,1.f})for(float w:{.918f,8.36f}){
      P post=a+u*(side*w)+Y*.065;
      box(post+Y*.29,u*.063,Y*.352,d*.072,chalk,22);
      tube(post+Y*.64,post+Y*.74,.099,.057,chalk,8,22);
      for(float ht:{.222f,.516f}){
        P b=post+Y*ht;
        bar(b,b+d*.73+Y*.303,.049,chalk,22);
      }
    }
   }
 }
 box(p-d*.64-Y*.185,u*8.73,Y*.184,d*1.95,grey,22);
 P foot=origin+u*1.52+d*1.56;
 P slope=d*11.55+Y*4.7808;
 box(foot+slope*.5+Y*.115,u*.86,Y*.109,slope*.5,grey*.64,22);
 for(int i=0;i<142;i++){
   float t=i/142.f,b=(i+1)/142.f;
   auto f=[&](float x){return foot+slope*x+u*(.478*sinf(x*tau*2.66))+Y*.278;};
   float w=.026+.148*sqrtf(t);
   tube(f(t),f(b),w,w,chalk*(.73+.17*sinf(i*.93)),9,22);
   if(i%3==0)for(int side:{-1,1}){
    P a=f(t);
    bar(a+Y*(w*.73),a+u*side*w+d*.153,.029,chalk,22);
   }
   if(i%5==1){
    P a=foot+slope*t+u*R(-.68,.68)+Y*.231;
    for(int k=0;k<8;k++)bar(a+X*.114*cosf(k*.74)+Z*.114*sinf(k*.74),a+X*.114*cosf(k*.74+.74)+Z*.114*sinf(k*.74+.74),.021,chalk*.87,22);
   }
 }
 for(float side:{-1.f,1.f}){
  P pillar=p+u*side*3.553;
  box(pillar+Y*3.02,u*.814,Y*3.11,d*.69,crimson,23);
  P end=p+u*side*7.68;
  box(end+Y*2.07,u*.43,Y*2.18,d*.58,crimson,23);
  box((end+pillar)*.5+Y*3.89,u*2.22,Y*.49,d*.61,teal,23);
  roof(p+u*side*5.98+Y*4.43,u,2.77,1.49,.97);
  roof(p+u*side*3.54+Y*6.06,u,1.99,1.52,1.21);
  for(float facing:{-1.f,1.f}){
   P a=pillar+d*(.709*facing);
   for(float w:{-.69f,.69f}){
    box(a+u*w+Y*3.02,u*.068,Y*3.,d*.049,blue);
    bar(a+u*w+d*.055*facing,a+u*w+Y*6+d*.055*facing,.018,gold);
   }
   for(int i=0;i<3;i++){
    P l=a+Y*(.579+i*.85+3.221);
    box(l,u*.535,Y*.346,d*.057,teal);
    for(int m=0;m<14;m++){
      auto loop=[&](int k){float a=k*tau/14;return l+d*.077*facing+u*(.321*cosf(a))+Y*(.192*sinf(a));};
      bar(loop(m),loop(m+1),.027,gold);
    }
    for(float side:{-1.f,1.f})bar(l-u*.595+d*.055*facing+Y*.38*side,l+u*.595+d*.055*facing+Y*.38*side,.019,chalk);
   }
   if(facing>0){
    for(int h=0;h<3;h++){
      P mid=a+Y*(.64+h*1.082);
      box(mid,u*.51,Y*.48,d*.049,teal);
      box(mid+d*.052,u*.416,Y*.396,d*.026,chalk,22);
      for(int g=0;g<6;g++){
       auto lotus=[&](float t){return mid+d*.117+u*(.29*cosf(t))+Y*(.26*sinf(t));};
       for(int s:{-1,1}){
         P v=lotus(g*PI/3);
         P q=lotus((g+s*.51)*PI/3)*.51+mid*.49+d*.055;
         bar(v,q,.041,crimson);
         bar(q,mid+d*.136,.03,blue);
       }
      }
      tube(mid+d*.086,mid+d*.157,.112,.069,gold,10);
    }
   }else{
   box(a+Y*1.61,u*.512,Y*1.535,d*.032,blue);
   auto dragon=[&](int m){float t=m/86.f;return a+Y*(.19+2.873*t)+u*(side*.309*cosf(4.5*PI*t))+d*(facing*.082);};
   for(int m=0;m<86;m++){
    tube(dragon(m),dragon(m+1),.039+m*.00085,.04+m*.00085,gold,7);
    if(m%3==0)bar(dragon(m),dragon(m)+u*side*.101+Y*.122,.017,chalk);
   }
   }
   P beam=(end+pillar)*.5+Y*3.88+d*(.676*facing);
   for(int k=-6;k<=6;k++){
     P l=beam+u*(k*.247);
     bar(l-Y*.32,l+Y*.32+u*.245,.043,gold);
     bar(l+Y*.32,l-Y*.32+u*.245,.027,blue);
   }
  }
 }
 box(p+Y*5.45,u*2.83,Y*1.645,d*.71,blue,23);
 for(float facing:{-1.f,1.f}){
  P front=p+d*facing*.793;
  for(float h:{3.81f,5.23f,5.58f,6.53f,6.93f}){
   box(front+Y*h,u*2.99,Y*.068,d*.079,crimson);
   bar(front+Y*h-u*2.93+d*facing*.086,front+Y*h+u*2.93+d*facing*.086,.027,gold);
  }
  for(int m=-14;m<=14;m++){
   P a=front+Y*6.047+u*(m*.198);
   for(int k:{-1,1})bar(a-Y*.368,a+Y*.368+u*(k*.32),.025,m%2==0?gold:teal);
   for(float h:{5.402f,6.724f})box(front+Y*h+u*(m*.2),u*.057,Y*.066,d*.037,chalk);
  }
  // Interior plaque and relief follow W81_129.
  sign(front+Y*4.533+d*facing*.022,u,2.83,facing>0?29:13,facing>0?4:3);
  if(facing>0){
    P panel=front+Y*6.045+d*.088;
    box(panel,u*2.821,Y*.385,d*.034,C(0xc3dacd),22);
    for(int k:{-1,1}){
     auto ribbon=[&](float t){return panel+u*(k*(.28+2.38*t))+Y*(.162*sinf(12*t+.4f))+d*.056;};
     for(int i=0;i<37;i++){
       P a=ribbon(i/37.f),b=ribbon((i+1)/37.f);
       tube(a,b,.063,.071,i%3?crimson:gold,6);
       if(i%2==0)bar(a,a+Y*(.084*cosf(i)+.097f)+u*.068*k,.016,teal);
     }
    }
    tube(panel+d*.036,panel+d*.11,.167,.122,brass,16);
  }
  for(int m=-10;m<=10;m++){
   P top=front+u*(m*.335)+Y*7.03;
   bar(top,top+Y*.302+d*(facing*1.12),.061,teal);
   box(top+d*(facing*.785),u*.113,Y*.112,d*.16,crimson,23);
  }
 }
 roof(p+Y*7.32,u,4.234,2.459,1.61);
 for(int k:{-1,1}){
   auto ridge=[&](float t){return p+Y*(8.98+.71*t*t*t)+u*(k*t*4.318);};
   for(int i=0;i<16;i++)bar(ridge(i/16.f),ridge((i+1)/16.f),.084,gold);
   tube(ridge(1),ridge(1)+Y*.301+u*(k*.189),.108,.012,charcoal,10);
 }
 tube(p+Y*8.9,p+Y*9.485,.19,.075,brass,10);
}
