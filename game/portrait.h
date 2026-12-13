// Posable hands and a separate expressive head. All part coordinates precede the character's world transform.
#include "hiking.h"
P portraitEye=O;
bool lookLens=false;
int smileLevel=1;
namespace portrait {
using namespace trekwalk;
struct Strand{float v[13];};
struct Parts {
 struct Digit{float x,y,z,near,crease;};vector<Digit> digit;
 vector<float> faceOcc,handOcc[6];vector<V2> creases;vector<Strand> hair;
 vector<Skin> face,hand[6]; vector<unsigned> headTri,handTri; vector<Vertex> temp;
 Parts(){
  FILE *fp=fopen("assets/portrait.bin","rb"); uint32_t n[4];
  if(!fp||fread(n,sizeof(n),1,fp)!=1)abort();
  auto read=[&](auto &v,unsigned k){v.resize(k);if(fread(v.data(),sizeof(v[0]),k,fp)!=k)abort();};
  read(face,n[0]);read(headTri,n[1]);for(auto &h:hand)read(h,n[2]);read(handTri,n[3]);fclose(fp);
  fp=fopen("assets/detail8.bin","rb");if(!fp)abort();
  read(faceOcc,n[0]);for(auto &h:handOcc)read(h,n[2]);read(creases,n[2]);
  uint32_t m=0;if(fread(&m,4,1,fp)!=1||m>30000)abort();read(hair,m);fclose(fp);
  fp=fopen("assets/hand9.bin","rb");if(!fp)abort();read(digit,n[2]);fclose(fp);
  temp.resize(max(face.size(),hand[0].size()));
 }
};
}
void renderPortrait(trekwalk::Joint *j,P pos,float yaw,float t,float speed,bool boat){
 static portrait::Parts model;
 auto &a=model;
 float dx=cosf(yaw),dz=sinf(yaw);
 auto turn=[&](P v){return P{v.x*dx+v.z*dz,v.y,v.z*dx-v.x*dz};};
 auto loc=[&](P v){return pos+turn(v)*.932f;};
 auto bone=[&](int i,P p,bool point=true){auto &m=j[i];F b={p.x,p.y,p.z,point?1.f:0.f};return P{simd_dot(m.row[0],b),simd_dot(m.row[1],b),simd_dot(m.row[2],b)};};
 vertices.reserve(vertices.size()+a.headTri.size()+2*a.handTri.size()+2850);
 P neck={0,1.627,.037},pivot=bone(2,neck);
 P eyeLocal=portraitEye-loc(pivot);
 P sight={eyeLocal.x*dx-eyeLocal.z*dz,eyeLocal.y-.112f,eyeLocal.x*dz+eyeLocal.z*dx};
 bool tracking=posing&&posing!=6&&lookLens;
 float desired=atan2f(-sight.x,-sight.z);
 float heading=clamp(desired,-1.14f,1.14f);
 float lift=clamp(atan2f(sight.y,hypotf(sight.x,sight.z)),-.37f,.37f);
 float smile=(!posing||posing==6)?0.f:(.45f+.55f*(smileLevel==2))*float(smileLevel!=0);
 float nod=.017f*sinf(t*2.7f)+.008f*sinf(t*1.63f);
 auto faceDir=[&](P v){
  if(!tracking)return bone(2,v,false);
  float ca=cosf(heading),sa=sinf(heading),cb=cosf(lift+nod),sb=sinf(lift+nod);
  float z=v.y*sb+v.z*cb;
  float lean=posing==7?.121f:posing==8?-.062f:.025f;
  P u={ca*v.x+sa*z,v.y*cb-v.z*sb,ca*z-sa*v.x};
  return P{u.x*cosf(lean)-u.y*sinf(lean),u.x*sinf(lean)+u.y*cosf(lean),u.z};
 };
 float blink=0;
 if(!posing){
   float b=fmodf(t+.49f,6.91f);
   blink=smooth(1-fabsf(b-2.67f)/.095f)+smooth(1-fabsf(b-6.02f)/.111f);
 }
 auto gauss=[](float x){return expf(-x*x);};
 for(int i=0;i<a.face.size();i++){
   auto v=a.face[i].v;
   P raw={v[0],v[1],v[2]},q=raw;
   float x=abs(q.x);
   if(q.z>.3){
     float mouth=gauss((x-.152f)/.097f)*gauss((q.y+.269f)/.127f);
     float cheek=gauss((x-.241f)/.165f)*gauss((q.y+.027f)/.154f);
     q.y+=smile*((.033f+.006f*(q.x<0))*mouth+.023f*cheek);
     q.x+=smile*.028f*mouth*(q.x<0?-1:1);
     q.z+=smile*(.022f*cheek-.021f*mouth);
     float socket=gauss((x-.195f)/.115f)*gauss((q.y-.169f)/.076f);
     q.y-=(q.y-.151f)*socket*min(1.0f,blink+.12f*smile);
     // Keep the eye openings while rounding both orbital surfaces in front of the lids.
     q.y+=(q.y-.153f)*socket*.22f;
     q.z+=.013f*socket;
     q.y+=.005f*smile*gauss((q.y-.099f)/.04f)*gauss((x-.205f)/.141f);
     q.y+=.003f*smile*gauss((q.y-.27f)/.024f)*(q.x<0?1:-1);
   }
   P r=P{-q.x*.174f,1.733f+q.y*.175f,.0095f-q.z*.184f};
   P n=P{-v[3],v[4],-v[5]};
   float blend=smooth((r.y-1.583f)/.071f);
   P point=(pivot+faceDir(r-neck))*blend+bone(1,r)*(1-blend);
   P normal=faceDir(n)*blend+bone(1,n,false)*(1-blend);
   a.temp[i]={loc(point),turn(normal),F{raw.x,raw.y,raw.z,31},V2{v[6],v[7]},V2{a.faceOcc[i],smile}};
 }
 for(auto i:a.headTri)vertices.push_back(a.temp[i]);
 if(simd_length(eyeLocal)<6.8f){
   // Tangent ribbons lift away from the head, taper at the tips and turn with the face.
   auto strandWorld=[&](P v){return loc(pivot+faceDir(P{-.174f*v.x,1.733f+.175f*v.y,.0095f-.184f*v.z}-neck));};
   vertices.reserve(vertices.size()+a.hair.size()*18+2*a.handTri.size()+8000);
   for(auto &strand:a.hair){
     auto z=strand.v;P root={z[0],z[1],z[2]},n={z[3],z[4],z[5]},tng={z[6],z[7],z[8]};
     P h=unit(cross3(n,tng))*z[10],normal=turn(faceDir(P{-n.x,n.y,-n.z}));
     P base=root-n*.0024f,tip=base+tng*z[9],rgb=C(0x282222)*z[12];
     P A=strandWorld(base-h),B=strandWorld(base+h);
     for(int k=1;k<=3;k++){
       float u=k/3.f;
       P c=base+(tip-base)*u+n*(z[11]*u*(3.45f-2.95f*u));P W=h*(1.12f-u);
       P D=strandWorld(c-W),E=strandWorld(c+W);
       if(k==3)E=D;
       quad(A,B,E,D,rgb,36,normal);A=D;B=E;
     }
   }
 }
 jacketCollar(loc,bone);
 for(int side:{-1,1}){
   int fore=side<0?7:13;
   P wrist=bone(fore,P{side*.286f,.948,-.018});
   P bx=bone(fore,X,false),by=bone(fore,Y,false),bz=bone(fore,Z,false);
   float grip=boat?1:smooth((speed-.13f)/.54f);
   int style=boat?2:0;
   if(posing==6){
     if(side==1){by=unit(P{.12f,-.41f,.916f});bx=unit(P{1,.08,-.13});style=2;}
     else {bx=unit(P{-.055f,1,.014f});by=unit(P{-.925f,-.145f,.362f});style=5;}
   }else if(posing==7&&side==1){
     by=unit(P{.159f,-.979f,.17f});bx=unit(P{.407f,.11f,.909f});style=4;
   }else if(posing==8&&side==1){
     by=unit(P{.31f,-.903f,.29f});bx=unit(P{-.074f,.021f,-1});style=2;
   }else if(posing==4&&side==1)style=3;
   else if(posing==5)grip=.19;
   bx=unit(bx-by*simd_dot(bx,by));bz=unit(cross3(bx,by));
   auto transform=[&](P q){return bx*(q.x*side)+by*q.y+bz*q.z;};
   // A narrow ribbed band conceals the joins during wrist flexion.
   P axis=unit(bone(fore,Y,false)+by*.41f);
   hikingSleeve(loc,bone,side,wrist,axis);
   P dark=C(0x2d4143);
   tube(loc(wrist-axis*.014),loc(wrist+axis*.045),.048,.053,C(0x2b3336),28,37,1,.012);
   tube(loc(wrist-axis*.017),loc(wrist-axis*.007),.048,.048,dark,28,37);
   // Adjustable velcro tab and stitched ridge at the cuff.
   P button=unit(bx-axis*simd_dot(axis,bx))*side;
   P belt=unit(cross3(axis,button));
   P patch=wrist+axis*.008+button*.049f;
   box(loc(patch),turn(belt)*.018,turn(axis)*.014,turn(button)*.002,C(0x232e32),37);
   bar(loc(patch-belt*.014f+button*.003f),loc(patch+belt*.014f+button*.003f),.0014,C(0x88816b),37);
   auto &hand=a.hand[style];
   for(int i=0;i<hand.size();i++){
    auto u=hand[i].v;auto v=a.hand[1][i].v;
    auto read=[&](int k){return style?u[k]:mix(u[k],v[k],grip);};
    P q={read(0),read(1),read(2)},n={read(3),read(4),read(5)};
    auto coord=a.digit[i];auto rest=a.hand[0][i].v;
    a.temp[i]={loc(wrist+transform(q)),turn(transform(n)),F{rest[0],rest[1],rest[2],32},V2{u[6],u[7]},V2{style?a.handOcc[style][i]:mix(a.handOcc[0][i],a.handOcc[1][i],grip),a.creases[i].x}};
    if(coord.near>.1f){
     a.temp[i].c=F{coord.x,coord.y,coord.z,39};
     a.temp[i].uv=V2{coord.near,u[7]};
     a.temp[i].pad.y=coord.crease;
    }
   }
   for(size_t h=0;h<a.handTri.size();h+=3){
     bool digit=true;
     for(int k=0;k<3;k++)digit&=a.temp[a.handTri[h+k]].c.w==39;
     for(int k=0;k<3;k++){
      auto i=a.handTri[h+k];Vertex v=a.temp[i];
      if(!digit){
       auto u=a.hand[0][i].v;v.c=F{u[0],u[1],u[2],32};v.uv={0,u[7]};v.pad.y=a.creases[i].x;
      }
      vertices.push_back(v);
     }
   }
 }
}
