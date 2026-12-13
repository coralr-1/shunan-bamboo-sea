// Soft shell supported by the shoulder yoke, the straps and the hips.
// Local space simulation follows the pelvis instead of inheriting camera motion.
template<class Loc,class Pose>
void shellCloth(Loc loc,Pose pose,float clock,float phase,float run,bool boat){
 constexpr int S=80,H=64,freeRows=27,N=(H+1)*S;
 struct State{
   P now[N],prev[N],goal[N];float shade[N],hang[N];
   float last=-10;int pose=-1;
 };
 static State m;
 auto f=[](int x,int y){return y*S+(x+S)%S;};
 auto gauss=[](float x){return expf(-x*x);};
 float sideLift[2];
 for(int i=0;i<2;i++){
   int s=i?1:-1;int joint=i?12:6;
   P shoulder=pose(joint,P{s*.207f,1.49,.064}),elbow=pose(joint,P{s*.273f,1.205,.058});
   sideLift[i]=smooth((elbow.y-shoulder.y+.296)/.38);
 }
 for(int j=0;j<=H;j++){
   float t=float(j)/H,fall=1-smooth(t/.48f);
   float hip=gauss((t-.155f)/.172f);
   float waist=gauss((t-.434f)/.196f);
   float radius=.215f-.017f*waist+.011f*hip-.031f*smooth((t-.782f)/.218f);
   float depth=.182f-.021f*t-.038f*smooth((t-.58f)/.42f);
   float center=.013f+.036f*t;
   for(int i=0;i<S;i++){
    int k=f(i,j);float a=tau*(float(i)/S-.5f),si=sinf(a),co=cosf(a),absX=fabsf(si);
    float raised=sideLift[si>0];
    float strap=gauss((absX-.632f)/.139f)*smooth((t-.36f)/.23f)*max(0.f,co);
    float diagonal=t-.306f*absX-.205f*raised*absX+.049f*sinf(a*4.7f+t*3.1f);
    float pull=raised*absX*gauss((t-.69f)/.42f);
    float hem=(.015f+.006f*cosf(a*5.0f)-.025f*co*co+.006f*sinf(9*a))*fall;
    float vertical=.0067f*sinf(a*12.f+3.74f*t+.56f*sinf(a*4.1f))+.004f*sinf(a*21.f-5*t);
    float ripples=(.0065f*sinf(diagonal*53.f+a*2.7f)+.0027f*sinf(diagonal*107.f+.2f*a))*(pull+.22f);
    float rumple=(.0063f*sinf(59.f*t+2.7f*sinf(3*a+.1f)+.56f*sin(8*a))+.0037f*sinf(105.f*t-1.6f*a+2.2f*cosf(5*a)))*hip;
    float crush=(vertical*(.23+.82*fall+.31*pull)+ripples+rumple)*(.34+.66*smooth(absX*6))-.007f*strap;
    crush-=.0062f*gauss((t-.056f)/.019f);
    float amp=1-smooth((t-.88)/.12);
    float y=.933f+.617f*t+hem+.047f*pull+.008f*sinf(a*3.7f+t*11.f)*amp;
    float x=si*(radius+crush+depth*.135f*co*co)+.0045f*co*sinf(9*t)*amp;
    float z=center-co*(depth+crush+.057f*si*si);
    // Gather the top around the collar opening instead of stretching it on arm raises.
    float neck=smooth((t-.853f)/.147f)*max(0.f,co);
    z=mix(z,.038f-.137f*co,neck);
    y-=.024f*neck;z-=.004f*gauss(a/.041f);
    P rest={x,y,z};
    float upper=smooth((t-.11f)/.48f);
    P target=pose(0,rest)*(1-upper)+pose(1,rest)*upper;
    float hemWind=(.003f+.014f*run)*sinf(a*4+clock*3+tau*phase)*fall;
    target+=X*(hemWind*si)+Z*(hemWind*co+.025f*run*fall);
    m.goal[k]=target;m.shade[k]=clamp(1.0f+crush*8.9f-.27f*strap-.09f*pull,.61f,1.15f);
    m.hang[k]=fall*(1-.5f*absX);
   }
 }
 float elapsed=clock-m.last;
 bool settle=elapsed<0||elapsed>.152f||m.pose!=posing||boat;
 if(settle){copy(m.goal,m.goal+N,m.prev);copy(m.goal,m.goal+N,m.now);}
 for(int k=freeRows*S;k<N;k++)m.now[k]=m.goal[k];
 int steps=settle?5:elapsed>0?clamp(int(ceilf(elapsed*60)),1,6):0;
 float dt=settle?1.f/60:elapsed/max(1,steps);
 for(int sub=0;sub<steps;sub++){
  for(int k=0;k<freeRows*S;k++){
    P v=(m.now[k]-m.prev[k])*.81f;
    m.prev[k]=m.now[k];m.now[k]+=v-Y*(9.81f*dt*dt*m.hang[k]);
    m.now[k]+=(m.goal[k]-m.now[k])*(.29f-.19f*m.hang[k]);
  }
  auto link=[&](int a,int b,float stiffness){
    P d=m.now[b]-m.now[a];float span=simd_length(m.goal[b]-m.goal[a]);
    P correction=d*(stiffness*(1.f-span/max(.0001f,simd_length(d))));
    m.now[a]+=correction*(b>=freeRows*S?1.f:.5f);
    if(b<freeRows*S)m.now[b]-=correction*.5f;
  };
  for(int it=0;it<3;it++){
   for(int j=freeRows-1;j>=0;j--)for(int i=0;i<S;i++){
    int k=f(i,j);link(k,f(i,j+1),.87f);link(k,f(i+1,j),.78f);link(k,f(i+1,j+1),.37f);
    P off=m.now[k]-m.goal[k];float r=.002f+m.hang[k]*.018f;
    m.now[k]=m.goal[k]+off*(r/max(r,simd_length(off)));
   }
  }
 }
 m.pose=posing;m.last=clock;
 vertices.reserve(vertices.size()+H*S*6+7100);
 auto vertex=[&](int i,int j){
   int k=f(i,j);
   P u=m.now[f(i+1,j)]-m.now[f(i-1,j)];
   P v=m.now[f(i,min(H,j+1))]-m.now[f(i,max(0,j-1))];
   P normal=unit(cross3(v,u));
   float t=j/float(H);
   P dye=C(0x637e8a)*m.shade[k];
   vtx(loc(m.now[k]),unit(loc(normal)-loc(O)),dye,38,(i-S*.5f)/S,t);
 };
 for(int j=0;j<H;j++)for(int i=0;i<S;i++){
   vertex(i,j);vertex(i,j+1);vertex(i+1,j);vertex(i+1,j);vertex(i,j+1);vertex(i+1,j+1);
 }
 for(int i=0;i<S;i++){
   auto inside=[&](int x,int j){P a=m.now[f(x,j)];return loc(a+(pose(0,P{0,1.003,.018})-a)*.165);};
   P a=loc(m.now[f(i,0)]),b=loc(m.now[f(i+1,0)]);
   quad(a,b,inside(i+1,0),inside(i,0),C(0x222e30),37);
   quad(inside(i,0),inside(i+1,0),inside(i+1,6),inside(i,6),C(0x283335),37);
   bar(a,b,.0025f,C(0x293d41),37);
 }
 for(int j=1;j<=H-2;j++){
   P a=m.now[f(S/2,j)]-Z*.002,b=m.now[f(S/2,j+1)]-Z*.002;
   bar(loc(a),loc(b),.0042,C(0x222d31),37);
   for(int h=0;h<3;h++){
     P u=a+(b-a)*(.33f*h)-Z*.0035;
     bar(loc(u-X*.0021),loc(u+X*.0021),.00104,C(0x737572),37);
   }
 }
}
