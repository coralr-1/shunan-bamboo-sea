// Portico and forecourt modelled from the labelled west-entrance photo M21.
// All dimensions are estimates. One wide unobstructed central opening for the game.
void westEntrance(P p,P d){
 P u=lateral(d),oxide=C(0x983f34),cedarwood=C(0x78483c),light=C(0xd0b697),slate=C(0x393d3b);
 auto spot=[&](float x,float z){return on(p+u*x+d*z);};
 for(int s:{-1,1}){
   clearGround(p+u*s*9,13.4);clearGround(p+u*s*10-d*14,13);
   clearGround(p+u*s*6-d*27,9);
   // Sloping roof, folded metal covering, ridge cap and red fascia.
   P ridge=p+Y*9.52,span=u*(s*10.47)-Y*3.13,normal=unit(Y+u*(s*.299));
   box(ridge+span*.5,span*.5,normal*.187,d*4.48,slate,22);
   for(int j=0;j<=54;j++){
     P at=ridge+span*(j/54.f)+normal*.194;
     bar(at-d*4.5,at+d*4.5,.026,C(0x777777),22);
   }
   for(float end:{-1.f,1.f}){
     P q=ridge+d*(4.49*end)+span*.5;
     box(q,span*.506,Y*.31,d*.096,oxide,23);
     bar(q+Y*.326-span*.51,q+Y*.326+span*.51,.044,slate,22);
     for(float xx:{4.06f,9.43f}){
       P foot=p+u*(xx*s)+d*(3.28*end);
       float h=9.36f-xx*.299f;
       box(foot+Y*(h*.5-1),u*.253,Y*(h*.5+1),d*.297,cedarwood,23);
       box(foot+Y*.08,u*.361,Y*.53,d*.388,C(0x777367),22);
       for(int a:{-1,1})bar(foot+u*(a*.232)+d*(.29*end),foot+Y*h+u*(a*.232)+d*(.29*end),.034,oxide,23);
     }
     P front=p+d*(end*3.7);
     box(front+u*s*4.9+Y*4.74,u*4.971,Y*.162,d*.193,cedarwood,23);
     for(int j=0;j<29;j++){
       float x=.18+j*.332,h=9.305-.299*x;
       box(front+u*(s*x)+Y*(h*.5+2.435),u*.048,Y*(h*.5-2.41),d*.104,light,23);
     }
     for(float ht:{5.36f,6.17f}){
       P mid=front-d*(.19*end)+u*(s*4.89)+Y*ht;
       box(mid,u*4.91,Y*.049,d*.049,cedarwood,23);
     }
     for(float xx:{3.f,8.06f})lantern(front+u*(s*xx)+Y*4.71,.283f);
     P b=front+Y*5.177+u*s*6.57+d*(end*.141);
     box(b,u*1.092,Y*.341,d*.095,slate,42);
     sign(b+d*(end*.119),u,1.052,end>0?34:33);
   }
   // Timber-framed side bays retain the view of green behind the plaza.
   P lodge=spot(s*13.39,.31);
   box(lodge+Y*1.75,u*3.24,Y*2.35,d*3.77,C(0xc9c5b7),22);
   for(int k=-4;k<=4;k++){
     P mid=lodge+u*(k*.64)-d*3.798;
     box(mid+Y*2.25,u*.279,Y*1.25,d*.042,C(0x345141),25);
     box(mid+Y*1.79,u*.34,Y*.05,d*.082,cedarwood,23);
     bar(mid+Y*.76+u*.305,mid+Y*3.61+u*.305,.054,cedarwood,23);
   }
   box(lodge+Y*4.16,u*3.69,Y*.164,d*4.12,oxide,23);
   // Shallow flower planters follow the grade outside the traffic lane.
   for(int j=0;j<4;j++){
     P b=spot(s*5.596,-8.79-j*2.512);
     box(b+Y*.215,u*.423,Y*.247,d*1.184,C(0x65402a),23);
     for(int k=0;k<4;k++){
       P a=b+Y*(.089+k*.099);
       box(a,u*.44,Y*.039,d*1.21,C(0x9b6244),23);
     }
     for(int k=0;k<22;k++){
       P a=b+d*R(-1.12,1.12)+u*R(-.36,.36)+Y*.404;
       spray(a,dir(k*1.43)+Y*.43,Y,R(.3,.61),C(0x669b3b));
       P fl=a+Y*R(.12,.39);bar(a,fl,.009,C(0x457234));
       tube(fl,fl+Y*.052,.049,.097,C(k%2?0xef575c:0xed91ab),6);
       tube(fl+Y*.052,fl+Y*.082,.096,.003,C(k%2?0xe03046:0xfea0ab),6);
     }
   }
   for(int k=0;k<5;k++){
     P st=spot(s*(7.1+2.52*k),-10.87);
     box(st+Y*.012,u*.052,Y*.013,d*2.26,C(0xe4e5e1),22);
   }
   P booth=spot(s*5.276,.71);
   box(booth+Y*.44,u*.81,Y*.56,d*1.59,light,22);
   box(booth+Y*1.686,u*.797,Y*.697,d*1.587,C(0x253c36),25);
   box(booth+Y*2.44,u*1.018,Y*.095,d*1.708,slate,22);
   for(int i:{-1,1})for(int j:{-1,1})bar(booth+u*(i*.795)+d*(j*1.58),booth+u*(i*.795)+d*(j*1.58)+Y*2.388,.057,cedarwood);
 }
 for(int end:{-1,1}){
   // Single-sided inscription. The rear plaque has a timber backing.
   P mid=p+Y*6.784+d*(end*3.992);
   box(mid,u*3.98,Y*.94,d*.062,cedarwood,23);
   mid+=d*(end*.07);P side=u*(-end*3.94),v=Y*.926;
   quad(mid-side+v,mid+side+v,mid+side-v,mid-side-v,P{31,6,0},19,d*end);
   for(int k:{1,-1})bar(mid-side+v*k,mid+side+v*k,.024,brass);
 }
 // Black-and-white panda ornaments above the eave.
 auto ornament=[&](P mid,float size){
   auto oval=[&](P at,P rad,P hue){
     auto node=[&](int i,int j){
      float a=i*tau/16,b=PI*(j/10.f-.5f);
      P v=dir(a)*cosf(b)+Y*sinf(b);
      auto rot=[&](P x){return u*x.x+Y*x.y-d*x.z;};
      return Vertex{mid+rot(at+v*rad)*size,rot(unit(v/rad)),F{hue.x,hue.y,hue.z,42}};
     };
     for(int j=0;j<10;j++)for(int i=0;i<16;i++){
       auto a=node(i,j),b=node(i+1,j),c=node(i+1,j+1),h=node(i,j+1);
       vertices.insert(vertices.end(),{a,b,c,a,c,h});
     }
   };
   P dark=C(0x15181b);
   oval(O,P{.57,.48,.452},white);
   for(float s:{-1.f,1.f}){
     oval(P{s*.424f,.35,0},P{.157,.159,.119},dark);
     oval(P{s*.201f,.011,.41},P{.104,.136,.045},dark);
     oval(P{s*.193f,.048,.453},P{.028,.024,.016},white);
     oval(P{s*.542f,-.41,.03},P{.144,.364,.194},dark);
   }
   oval(P{0,-.139,.45},P{.078,.043,.039},dark);
 };
 ornament(p-u*6+Y*8.46-d*4.606,1.13);
 ornament(p-u*5.39+Y*7.31-d*4.154,.622);
}
