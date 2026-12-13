// Fabric panels through a curved elbow. Parallel transport prevents twisting at the cuff.
template<typename Loc,typename Bone>
void hikingSleeve(Loc loc,Bone bone,int side,P wrist,P wristAxis){
 int b=side<0?6:12;
 P start=bone(b,P{side*.207f,1.49,.064}),bend=bone(b+1,P{side*.273f,1.205,.058});
 P d=unit(bend-start),e=unit(wrist-bend);
 const int L=62,M=32;
 auto center=[&](float t){
   float w=.15;
   P left=start+(bend-start)*(t*2),right=bend+(wrist-bend)*(t*2-1);
   if(t<.5f-w)return left;
   if(t>.5f+w)return right;
   float f=(t-.5f+w)/(w*2);
   return (bend+(start-bend)*w*2)*(1-f)*(1-f)+bend*(2*f*(1-f))+(bend+(wrist-bend)*w*2)*f*f;
 };
 P along=unit(cross3(d,abs(d.z)>.94?Y:Z));
 Vertex prev[M+1],row[M+1];
 for(int i=0;i<=L;i++){
  float t=i<=6?-.157f*(1.f-i/6.f):(i-6.f)/(L-6.f);
  P mid=center(t);
  P axis=unit(center(t+.017f)-center(t-.017f));
  along=unit(along-axis*simd_dot(axis,along));
  P normal=unit(cross3(axis,along));
  float slope=smooth((t-.05)/.45);
  float thick=mix(.086,.073,slope)-.020f*smooth((t-.69)/.30);
  float cap=t<0?sqrtf(max(0.f,1.f-t*t/(.157f*.157f))):1.f;
  float tight=expf(-powf((t-.55f)/.19f,2.f));
  for(int h=0;h<=M;h++){
   float w=tau*h/M;
   P n=along*cosf(w)+normal*sinf(w);
   auto fold=[&](float t,float w){
      float z=sin(51*t+2.7*sin(w*2+t*9))*.52+sin(t*92+sin(w*3+t*12)*2)*.33+sin(24*t+cosf(w*4)*1.5)*.51;
      return z*(.48f+.73f*tight+.5f*smooth((t-.72f)/.23f));
    };
    float creases=fold(t,w);
    float slopeY=(fold(t+.007f,w)-fold(t-.007f,w))*4.7f;
    float slopeX=(fold(t,w+.05f)-fold(t,w-.05f))*.77f;
   float bulge=1.f+(.056f+.041f*tight)*creases+.035f*cos(3*w+5*t);
   if(h==M){row[h]=row[0];row[h].uv.x=1;continue;}
   P point=mid+n*(thick*cap*bulge);
   P dirn=unit(n*cap+axis*(min(0.f,t*6.37f)-slopeY*.146f)-(normal*cosf(w)-along*sinf(w))*slopeX);
   float ao=.84f+.097f*creases+.063f*simd_dot(n,X)*side;
   if(h==4||h==22)ao*=.89;
   row[h]={loc(point),unit(loc(dirn)-loc(O)),F{.47f*ao,.594f*ao,.667f*ao,33},V2{h/float(M),t}};
   if(i==L)row[h].p=loc(wrist+n*.044);
  }
  if(i)for(int h=0;h<M;h++)vertices.insert(vertices.end(),{prev[h],prev[h+1],row[h],row[h],prev[h+1],row[h+1]});
  copy(row,row+M+1,prev);
 }
}
template<typename Loc,typename Bone>
void jacketCollar(Loc loc,Bone bone){
 // Roll the standing collar into two curved, lined plackets instead of a solid ring.
 auto ring=[&](float a,float t,float inset){
   float front=max(0.f,cosf(a)),val=powf(front,4);
   float w=mix(.163f,.105f,t)+inset;
   float height=1.496f+.045f*(1.f-val)*(1.f-t)+t*(.149f-.039f*val)+.008f*sinf(a*2.7f+t*2);
   P q=P{w*sinf(a),height,.038f-cosf(a)*(w+.003f)-.02f*val*t};
   q.z+=.004f*sinf(9*a+6*t)*sinf(t*3.14f);
   P u=bone(1,q),v=bone(2,q);return loc(u*(1-.26*t)+v*(.26*t));
 };
 for(int k=0;k<52;k++){
   auto heading=[&](int i,float t){float q=i/52.f;return q*tau+(.024f+.218f*smooth((t-.31f)/.69f))*(1-2*q);};
   for(int h=0;h<8;h++){
    float s=h/8.f,t=(h+1)/8.f;
    float a=heading(k,s),b=heading(k+1,s),c=heading(k+1,t),d=heading(k,t);
    P A=ring(a,s,0),B=ring(b,s,0),C0=ring(c,t,0),D=ring(d,t,0);
    P col=h<7?C(0x5c7583):C(0x394b51);
    auto panelVertex=[&](float a,float t,P p,float u){
      P dx=ring(a+.008f,t,0)-ring(a-.008f,t,0);
      P dy=ring(a,t+.012f,0)-ring(a,t-.012f,0);
      vtx(p,unit(cross3(dy,dx)),col,37,u,t*.206f);
    };
    float lf=k/30.f,rt=(k+1)/30.f;
    panelVertex(a,s,A,lf);panelVertex(b,s,B,rt);panelVertex(c,t,C0,rt);
    panelVertex(c,t,C0,rt);panelVertex(d,t,D,lf);panelVertex(a,s,A,lf);
    quad(ring(b,s,-.009),ring(a,s,-.009),ring(d,t,-.009),ring(c,t,-.009),C(0x242d2f),37);
    if(k==0||k==51){
      P e=k?B:A,f=k?C0:D;
      bar(e,f,.0051,C(0x28383e),37);
      for(int q=0;q<4;q++){
       P pos=e+(f-e)*(.245f*q);
       bar(pos,pos+(f-e)*.123,.0037,C(0x9c9788),37);
      }
    }
    if(h==7){
     quad(D,C0,ring(c,1,-.009),ring(d,1,-.009),C(0x1f2c30),37);
     bar(C0,D,.0024,C(0x303d42),37);
    }
   }
 }
 // Fleece layer behind the opening covers the seam at the base of the neck.
 for(int i=-12;i<12;i++){
   auto band=[&](int i,float t){
     float a=i*.058f;
     P q={.101f*sinf(a),1.52f+.071f*t,.031f-cosf(a)*(.134f-.029f*t)};
     return loc(bone(1,q)*.91f+bone(2,q)*.09f);
   };
   quad(band(i,0),band(i,1),band(i+1,1),band(i+1,0),C(0x323535),37);
   bar(band(i,1),band(i+1,1),.003,C(0x41454a),37);
 }
 // Webbing pull with a metal slider.
 P zip=ring(0,.32,.005);
 P h=unit(bone(1,Y,false)),x=unit(bone(1,X,false)),z=unit(bone(1,Z,false));
 h=unit(loc(h)-loc(O));x=unit(loc(x)-loc(O));z=unit(loc(z)-loc(O));
 box(zip,x*.008,h*.011,z*.004,C(0x786445),37);
 P a=zip-z*.008,b=a-h*.044+x*.009-z*.008;
 tube(a,b,.005,.005,C(0x202929),8,37,.46);tube(b,b-h*.018,.005,.005,C(0xbc6533),8,37,.46);
}
