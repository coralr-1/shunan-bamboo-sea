void raft(P p,float t){
 P tan=C(0xbc8746),black=C(0x39211a);
 for(int i=-8;i<=8;i++){
 P a=p+X*(i*.111)+Z*(2.15+.09*sin(i*48.f)),b=a-Z*4.6;
 tube(a,b,.055,.055,tan*(.92+.19*cosf(7*i)),9,1);
 tube(a,a+Z*.012,.052,0,black,9);
 P edge=b-Z*.65+Y*.16;
 tube(b,edge,.055,.048,tan,9,1);
 tube(edge,edge-Z*.008,.049,0,black,9);
 }
 for(int j:{-2,-1,1,2}){
 P q=p+Z*(j*.92)+Y*.077;
 bar(q-X,q+X,.055,tan,1);
 for(int i=-8;i<=8;i+=2)bar(q+X*(i*.111)-Z*.08,q+X*(i*.111)+Z*.08,.03,black);
 }
}
// Cross sections share a local frame, so fabric stays joined at elbows and knees.
struct Section {P origin;float w,d,fold,shift;};
template<typename S> void garment(S section,int rings,int samples,P tint,P axis=X,int mat=20){
 auto sample=[&](int i,float t){
   auto r=section(clamp(i,0,rings));
   P along=unit(section(min(rings,i+1)).origin-section(max(0,i-1)).origin);
   P v=unit(cross3(axis,along)),u=unit(cross3(along,v));
   float wave=.54*cosf(9*t+r.shift)+.25*cosf(15*t-r.shift*.37f)+.21*sinf(19*t+.7*r.shift);
   float crinkle=(1+r.fold*wave);
   return r.origin+(u*r.w*cosf(t)+v*r.d*sinf(t))*crinkle;
 };
 struct Sample{P p,n;float u,v;};
 Sample row[81],prev[81];
 for(int i=0;i<=rings;i++){
  for(int j=0;j<=samples;j++){
   float t=tau*j/samples;
   P pt=sample(i,t);
   P dt=sample(i,t+.013)-sample(i,t-.013);
   P dl=sample(min(rings,i+1),t)-sample(max(0,i-1),t);
   P n=unit(cross3(dl,dt));
   row[j]={pt,n,j*2.f/samples,i*1.f/rings};
   if(i&&j){
    auto put=[&](Sample a){vtx(a.p,a.n,tint,mat,a.u,a.v);};
    put(prev[j-1]);put(row[j-1]);put(row[j]);put(prev[j-1]);put(row[j]);put(prev[j]);
   }
  }
  copy(row,row+samples+1,prev);
 }
}
void ell(P p,float w,float h,float d,P c,int mat=20,int n=14){
 garment([&](int i){
   float t=PI*(i/9.f-.5f)*.997f;
   return Section{p+Y*h*sinf(t),w*cosf(t),d*cosf(t),0,0};
 },9,n,c,X,mat);
}
void poet(P pos,float phase,float run,float t,bool boat,float yaw=0){
 size_t start=vertices.size();
 const P linen=C(0xbdb9a2),red=C(0x9d2215),robe=C(0x173b40),inner=C(0x22353a),boot=C(0x44291d),gold=C(0xd89c4f),skin=C(0xd99770),black=C(0x211c1c),hair=C(0x221b1d);
 float a=phase*tau,paddle=t*2.7;
 float breath=.007*sinf(t*2.1);
 float bend=.015+run*.135+(boat?.116+.051*cosf(paddle):0);
 float bob=(-.021*cosf(a*2-2.1)+.012)*run;
 float turn=cosf(a-.27)*run;
 P hip=Y*(.919+bob-.042*run)+X*(.021*sinf(a)*run);
 P waist=hip+Y*.151-Z*(.24*bend);
 P chest=hip+Y*(.503+breath)-Z*bend+X*(.017*turn);
 P neck=chest+Y*.106-Z*.016,head=neck+Y*.124-Z*.026;
 P elbows[2];
 for(int k:{1,-1}){
  float f=phase+(k==1?.5:0);f-=floorf(f);
  float support=.45-.063*run;
  float v=sat((f-support)/(1-support));
  float reach=.4+.057*run;
  float stride=f<support?mix(-reach,reach,f/support):reach*cosf(v*PI)+.086*sin(tau*v);
  float lift=sinf(v*PI)*(.24+.118*cosf(v*PI));
  float tilt=run*(.78*sin(v*PI)*(.63+.62*cosf(PI*v))+.11*sin(tau*f-.75));
  P h=hip+X*(k*.087)+Z*.023*turn*k;
  P foot=X*(k*.105)+Z*(stride*run+k*.085*(1-run))+Y*(.088+lift*run+max(0.f,tilt)*.115);

  P axis=foot-h;
  P knee=(h+foot)*.5+unit(cross3(X,axis)+X*(k*.05))*sqrtf(max(.0004f,.216f-simd_length_squared(axis)*.25f));
  auto leg=[&](float v){return v<.5f?h+(knee-h)*(2*v):knee+(foot-knee)*(2*v-1);};
  garment([&](int j){
    float u=j/20.f;
    float w=.119-.066*u+.012*sinf(PI*u*1.1)+.007*sinf(u*43);
    return Section{leg(u),w,w*1.02f,.094f,u*4};
  },20,21,inner);
  garment([&](int j){
    float u=j/11.f;
    float w=.085-.024*u+.0035*cosf(28*u);
    return Section{leg(.64+u*.36),w,w*1.03f,.056f,u*3};
  },11,18,boot);
  for(int j=0;j<5;j++){
    float q=.647+j*.068;
    tube(leg(q),leg(q+.022),.091-.005*j,.091-.005*j,j==0?gold*.73f:black,15,20);
  }
  P forward=Y*(-sinf(tilt))-Z*cosf(tilt),up=Y*cosf(tilt)-Z*sinf(tilt);
  garment([&](int j){
   float u=j/12.f;
   float shape=.15+.85*powf(max(.0001f,sinf(u*PI)),.37f);
   return Section{foot+forward*(.287*u-.082)-up*(.008+.025*u),.068f*shape,(.089f-.05f*u)*shape,.028f,u};
  },12,16,boot);
  for(int j=0;j<4;j++){
    P sole=foot+forward*(.071*j-.044)-up*(.072-.014*(j==3));
    box(sole,X*(j==3?.047:.059),up*.013,forward*.038,black,20);
  }
  // Opposite arm leads, with wrist and elbow driven by the upper-arm angle.
  P shoulder=chest+X*(.177*k)+Z*(.046*k*turn)-Y*.011;
  float swing=-.11-.79*cosf(f*tau+.063)*run;
  P elbow=shoulder+X*.079*k+Z*(.296*sinf(swing))-Y*(.296*cosf(swing));
  float fore=swing-(.19+1.12*run);
  P wrist=elbow+X*k*(.014-.083*run)+Z*(.26*sinf(fore))-Y*(.26*cosf(fore));
  P grip=P{.444f,1.19f+.128f*cos(paddle),-.32f-.31f*sin(paddle)};
  P shaft=unit(P{.47,-1.,.28-.41*sin(paddle)});
  if(boat){
   wrist=grip-shaft*(k==1?0:.44)+Z*.069+Y*.012;
   P a=wrist-shoulder;
   P b=unit(cross3(a,cross3(P{float(k),-.65f,0},a)));
   elbow=(shoulder+wrist)*.5+b*sqrtf(max(.006f,.103f-simd_length_squared(a)*.25f));
  }
  elbows[k==1]=elbow;
  P upper=elbow-shoulder,low=wrist-elbow;
  auto sleeve=[&](float u){
    float b=smooth((u-.39)/.22);
    return shoulder+upper*(u*2)*(1-b)+(upper+low*(u*2-1))*b;
  };
  garment([&](int j){
    float u=j/22.f*.846f-.113f;
    float w=(.083+.004*cosf(27*u)+.009*cosf(51*u)*smooth((u-.22)*6)+.011*u);
    w*=.41+.59*smooth((u+.116)/.126);
    w*=1-.28*smooth((u-.59)*6);
    return Section{sleeve(u),w,w*1.047f,.09f,3.8f*sinf(7*u)};
  },22,28,linen);
  garment([&](int j){
    float u=j/9.f;
    float w=.091-.04*u;
    return Section{elbow+low*(.387+.64*u),w,w,.043f,u*4};
  },9,18,boot);
  for(int j=0;j<4;j++){
    float u=.402+j*.164,w=.093-.0105*j;
    tube(elbow+low*u,elbow+low*(u+.045),w,w,j%3?black:gold*.78f,16,20);
  }
  P hand=boat?wrist-Z*.069-Y*.012:wrist+unit(low)*.065;
  tube(wrist,hand,.043,.039,skin,14,24);
  ell(hand,.039,.048,.045,skin,24,12);
  for(int j=0;j<4;j++){
    P a=hand+Z*(.021*j-.032)+X*(k*.016);
    P b=a-Y*(.044-.008*abs(j-1))-X*k*.008;
    tube(a,b,.012,.011,skin,8,24);
    tube(b,b-X*k*.036,.011,.007,skin*.86,8,24);
  }
  tube(hand-Z*.041,hand-Y*.022-Z*.034-X*.033*k,.016,.012,skin*.87,8,24);
  if(boat&&k==1){
   P oar=hand+shaft*1.39,top=hand-shaft*.69;
   bar(top,oar,.022,C(0xb28a4c),1);tube(oar,oar+(oar-hand)*.34,.043,.115,C(0x785333),8,0,.27);
  }
 }
 garment([&](int i){
   float u=i/24.f;
   P b=waist+(chest-waist)*(u*1.53-.31);
   float w=.156+.047*powf(abs(cosf(u*PI*1.14)),2)-.102*smooth((u-.84)/.16);
   return Section{b,w,w*.717f,.057f,1.72f*cosf(u*9)+turn*.55f};
 },24,40,robe);
 // Overlapping skirt panels with a vent and narrow brocade edging.
 for(int k:{-1,1}){
  auto cloth=[&](float u,float v){
   float theta=-1.42+3.01*u+.15*v;
   float gather=1+.069*sinf(15*theta+1.32*v+.32*sinf(t*3+v*5))+.026*cosf(24*theta+2*v);
   float wave=.041*sinf(t*3.47+u*5-4*v);
   float len=.449+.166*u+.056*sin(PI*u);
   float sweep=v*v*(.036+.195*run+.123*k*run*cos(a-1.6*v)+wave);
   return waist-Y*(v*(len+.025*cos(2*a)*run))+X*k*(.169+.089*v)*cosf(theta)*gather+
          Z*((.13+.134*v)*sinf(theta)*gather+v*bend+sweep-.136*run*(1-u)*v);
  };
  auto put=[&](float u,float v,P col){
   P p=cloth(u,v);
   P n=unit(cross3(cloth(u+.002,v)-cloth(u-.002,v),cloth(u,v+.002)-cloth(u,v-.002)))*k;
   vtx(p,n,col,20,u*1.74,v*1.5);
  };
  for(int i=0;i<42;i++)for(int j=0;j<22;j++){
   float u=i/42.f,U=(i+1)/42.f,v=j/22.f,V=(j+1)/22.f;
   P shade=(j==20||i==0||i==41)?gold*.61f:j==21?boot:robe*(.92+.094*cosf(u*41));
   if(j==18||j==19)shade=shade*(i%3==j%2?1.69f:1.04f);
   put(u,v,shade);put(U,v,shade);put(U,V,shade);put(u,v,shade);put(U,V,shade);put(u,V,shade);
  }
  for(int j=0;j<66;j++){
   float u=j/66.f;
   bar(cloth(u,.806),cloth(u+.0152,.806),.0025,gold*.76f);
  }
 }
 garment([&](int i){float u=i/6.f;return Section{waist+Y*(.11*u-.069),.185f-.012f*u,.148f-.015f*u,.02f,u};},6,40,boot);
 tube(waist-Y*.038,waist+Y*.012,.187,.18,red,44,20,.808,.023);
 for(int k:{-1,1}){
  float z=.156*k;
  for(float h:{-.054f,.022f})bar(waist+Y*h+Z*z-X*.052,waist+Y*h+Z*z+X*.052,.006,gold);
  for(float x:{-.051f,.051f})bar(waist+X*x+Z*z-Y*.054,waist+X*x+Z*z+Y*.022,.006,gold);
 }
 P center=waist+Z*.129+X*.114-Y*.068;
 box(center,X*.076,Y*.073,Z*.034,boot);box(center+Y*.028+Z*.031,X*.077,Y*.031,Z*.009,C(0x734123));
 tube(center+Z*.037,center+Z*.052,.011,.011,gold,10);tube(center+Z*.052,center+Z*.053,.011,0,gold,10);
 for(int j=-7;j<=7;j++){
  P p=center+X*.009*j+Y*.006+Z*.042;
  bar(p,p+X*.006,.0014,gold);
 }
 for(int k:{-1,1})for(int j=0;j<21;j++){
   float v=j*.05;P p=waist+Y*(.012+v*.39)+X*(.142-v*.295)+Z*k*(.131+.031*sin(PI*v))-Z*bend*.71*v;
   box(p,X*.02,Y*.013,Z*.011,boot);
 }
 // Gathered shoulder mantle. The drop is shorter over the raised arms.
 auto mantle=[&](float a,float u){
   float side=cosf(a),back=sinf(a);
   float lift=side*side*run*.062;
   float fold=1+.071*sinf(9*a+u*1.25)+.028*cosf(15*a+u*1.68);
   float r=.097+.222*powf(u,.597);
   return neck+X*(r*side*fold)+Z*(back*(.097+.094*sqrtf(u))*fold+.032*u+.086*u*turn*side)+Y*(.022-u*(.212+.059*back-lift)+.013*sinf(a*5)*u);
 };
 for(int i=0;i<64;i++){
  float a=i*tau/64,b=(i+1)*tau/64;
  for(int j=0;j<13;j++){
   float v=j/13.f,w=(j+1)/13.f;
   P A=mantle(a,v),B=mantle(b,v),C=mantle(b,w),D=mantle(a,w);
   P c=(j==11?gold*.75f:j==12?boot:red)*(.956+.052*sinf(i*.642));
   quad(A,B,C,D,c,0,unit(cross3(B-A,D-A)));
  }
  bar(mantle(a,.786),mantle(b,.786),.0025,gold*.75f);
 }
 garment([&](int i){
   float u=i/12.f;
   float r=.126+.012*cosf(13*u)-.032*u;
   return Section{neck+Y*(.111*u-.048)-Z*.026,r,r*.973f,.072f,u*3};
 },12,38,red*.76);
 // Low brim, layered hair, eyes under the shadow, fabric face covering.
 ell(head+Z*.013,.094,.132,.11,hair,20,25);
 ell(head-Z*.026,.083,.118,.098,skin,24,28);
 for(int k:{-1,1}){
   ell(head+X*.082*k-Y*.019,.015,.029,.019,skin,24);
   P eye=head+X*(.034*k)-Z*.116-Y*.004;
   ell(eye,.016,.0052,.004,linen*.8,24);
   ell(eye-Z*.004,.005,.005,.002,black,24);
   P brow=eye+Y*.014;
   bar(brow-X*.019*k-Z*.006,brow+X*.012*k+Y*.004,.0047,hair);
   bar(brow+X*.012*k+Y*.004,brow+X*.029*k+Z*.012,.003,hair);
   P root=head+X*.069*k-Z*.052+Y*.066;
   for(int j=0;j<10;j++){
    P from=root+Z*.006*j+X*.002*j*k;
    for(int h=1;h<=7;h++){
     P to=root+Y*(-.025*h)+X*k*(.017*sinf(h*.47)+.014+j*.002)+Z*(.006*j+.004*h-.016*sin(h*.59));
     tube(from,to,.0062-.0006*h,.0054-.00061*h,hair*(1+.044*j),5);
     from=to;
    }
   }
   bar(head+X*.133*k+Y*.057,neck+X*.065*k-Z*.085,.0035,boot);
 }
 ell(head-Y*.018-Z*.122,.012,.026,.014,skin*.91,24);
 garment([&](int i){
  float u=i/10.f;
  return Section{head-Y*(.11-.081*u)-Z*(.038+.011*u),.088f+.006f*u,.09f+.008f*u,.045f,3.8f*u};
 },10,32,C(0x482627));
 P brim=head+Y*.079-Z*.007;
 auto weave=[&](float f,float r){
   float h=.149*powf(1.-r,1.24)-.012*r+.007*sinf(f*3)*r;
   return brim+dir(f)*(.335*r)+Y*(h+.034*sinf(f)*r);
 };
 for(int i=0;i<72;i++){
  float u=i*tau/72,v=(i+1)*tau/72;
  for(int j=0;j<13;j++){
   float r=(j+.12)/13.12f,s=(j+1.12)/13.12f;
   P a=weave(u,r),b=weave(v,r),c=weave(v,s),d=weave(u,s);
   P straw=C(0xc89952)*(.96+.076*cosf(i*15+j*7.7));
   P normal=unit(cross3(b-a,d-a));
   auto put=[&](P p,float x,float y){vtx(p,normal,straw,9,x/72,y/13);};
   put(a,i,j);put(b,i+1,j);put(c,i+1,j+1);put(a,i,j);put(c,i+1,j+1);put(d,i,j+1);
   if(i%4==0)bar(a,b*.02+d*.98,.0024,C(0x5d4527));
  }
  bar(weave(u,1),weave(v,1),.0062,boot);
  for(float l:{.35f,.86f,.948f})bar(weave(u,l),weave(v,l),.002,C(0x694323));
 }
 tube(brim+Y*.14,brim+Y*.159,.034,.012,boot,16);
 // Tied hair and trail ribbons move with different delays.
 for(int i=0;i<14;i++){
   auto strand=[&](float u){
    float angle=i*2.399+u*4.4;
    return head+Z*(.111+.127*u+u*u*run*.13)+Y*(-.031-.418*u+.031*u*sinf(4*t-u*6))+
     X*(.049*u*sinf(3.84*t-6*u)+.033*sinf(angle)*(1-.62*u))+Z*(.018*cosf(angle));
   };
   for(int j=0;j<14;j++){
    float u=j/14.f;
    tube(strand(u),strand(u+.072),.011-.009*u,.01-.009*u,hair*(.81+.42*sinf(47*i)),5);
   }
   if(i==0)tube(strand(.21),strand(.249),.039,.039,gold,14);
 }
 // Weathered bamboo case and braided straps, fixed in the torso frame.
 P tail=waist-X*.156+Y*.007+Z*.21;
 P top=chest+X*.209+Y*.068+Z*.256;
 P axis=top-tail;
 tube(tail,top,.048,.048,C(0x985e33),20,0,.98,.014);
 for(int j=0;j<=11;j++){
   P q=tail+axis*(j/11.f);
   if(j==0||j==11){tube(q-axis*.034,q+axis*.034,.052,.052,C(0x41302a),20);tube(q+axis*.034,q+axis*.035,.052,0,boot,20);}
   else if(j==3||j==8){for(int i=-2;i<=2;i++){P a=q+axis*(i*.013);bar(a,a+axis*.014,.0515,i==0?gold:boot);}}
   else bar(q,q+axis*.005,.049,C(0xc08d50));
 }
 P knot=tail+axis*.13;
 for(int k=0;k<6;k++){
  P p=knot+Z*.053+X*.007*k;
  P q=p-Y*(.106+.01*k)+Z*(.029+run*.13)+X*.022*sin(t*4);
  bar(p,q,.0034,red);tube(q,q-Y*.02,.008,.006,gold,7);bar(q-Y*.02,q-Y*.086+Z*.033,.005,red);
 }
 for(int k:{-1,1})for(int j=0;j<42;j++){
 auto silk=[&](int j,int r){
 float l=j/42.f,L=l*(k==1?1:.75);
 return neck+X*(k*.082+L*(.18*k+.134*sin(t*4-L*7))+.054*r)+Y*(-L*(.688-run*.37)+.082*L*sin(10*L-t*5)+r*.041*cos(L*6+t))+Z*(.18+L*(.36+run*.49)+.049*sin(t*4+L*7));
 };
 quad(silk(j,0),silk(j,1),silk(j+1,1),silk(j+1,0),red*(.9+.2*sin(j*.39-t*4)),10);
 }
 for(size_t i=start;i<vertices.size();i++){
 auto rot=[&](P v){return X*(v.x*cos(yaw)+v.z*sin(yaw))+Y*v.y+Z*(v.z*cos(yaw)-v.x*sin(yaw));};
 if(vertices[i].c.w==0){
   vertices[i].c.w=20;
   // Use local coordinates so cloth fibres follow the traveller.
   auto q=vertices[i].p;
   vertices[i].uv=V2{q.x+q.z*.56f,q.y+.12f*q.z}*2.7;
  }
  vertices[i].p=pos+rot(vertices[i].p);vertices[i].n=rot(vertices[i].n);
 }
}
void awning(P p){
 for(int s:{-1,1}){
  P start=p+X*(s*.76);
  for(int j:{-1,1})bar(start+Z*j,start+Z*j+Y*1.37,.047,C(0x795335));
  box(start+Y*.44,X*.12,Y*.055,Z,X.x*C(0x985732));
 }
 for(int j=0;j<28;j++){
 auto at=[&](int i){return p+X*(.97*cosf(i*PI/28))+Y*(1.21+.53*sinf(i*PI/28));};
 P a=at(j),b=at(j+1);quad(a-Z*1.45,a+Z*1.45,b+Z*1.45,b-Z*1.45,C(j%4==0?0xae7139:0xd19a4d));
 }
}
void wind(P center,float t){
 rng.seed(444);
 for(int i=0;i<550;i++){
 float y=R(0,12)-t*R(.31,1.02);y-=12*floor(y/12);
 P p={R(-4,4)+sin(t*1.4+i)*.76,y,R(-58,7)+sin(t*.72+i)*.88};
 leaf(p,p+dir(i+t)*R(.066,.146)+Y*(.04*sin(t*5+i)),.012,C(i%3==0?0xd4ac36:0x9cad44),4);
 }
}
void birds(float t){
 for(int i=0;i<11;i++){
 float v=t-26;
 P p={-28.f+8*sinf(i*2.7),25+sin(i*4.9)*4.f+v*.63f,-56.f+v*8+i*2.8f};
 float a=sin(12*t+i*14.1)*(.5+.5*cosf(t*2.5+i));
 P c=C(0x353b3b);
 tube(p-Z*.35,p+Z*.22,.043,.012,c,6);
 for(int k:{1,-1}){
 P joint=p+X*k*.38+Y*(.3*a+.062);
 P end=joint+X*k*(.38-.12*abs(a))+Y*(.37*a-.046)+Z*(-.17);
 quad(p+Z*.06,p-Z*.18,joint-Z*.11,joint+Z*.08,c,0,Y);
 quad(joint+Z*.08,joint-Z*.11,end-Z*.013,end,c,0,Y);
 }
 }}
