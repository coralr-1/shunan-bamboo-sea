// 15-joint CPU palette, local-space retargeting from 人物制作/skin.py.
bool modern=true; int posing=0;
namespace trekwalk {
struct Skin { float v[8]; };
struct Joint { F row[3]; };
struct Binding { uint8_t idx[4]; };
struct Model {
 vector<Skin> man,bag;
 vector<Binding> bone;vector<F> weight;
 vector<uint32_t> face,inset,pack;
 vector<Vertex> out;
 Joint clips[11][48][15];
 Model(){
  FILE *fp=fopen("assets/walker.bin","rb"); uint32_t n[5];
  if(!fp||fread(n,sizeof(n),1,fp)!=1)abort();
  auto read=[&](auto &v,unsigned k){v.resize(k);if(fread(v.data(),sizeof(v[0]),k,fp)!=k)abort();};
  read(man,n[0]);read(bone,n[0]);read(weight,n[0]);read(face,n[1]);read(inset,n[2]);read(bag,n[3]);read(pack,n[4]);
  if(fread(clips,sizeof(clips),1,fp)!=1)abort();fclose(fp);
  out.resize(max(man.size(),bag.size()));
 }
};
}
#include "portrait.h"
#include "shellcloth.h"
void hero(P pos,float phase,float run,float t,bool boat,float yaw=0){
 if(!modern){poet(pos,phase,run,t,boat,yaw);return;}
 using namespace trekwalk;
 static Model model;
 auto &a=model;
 float cycle=t*2.7f/tau;
 float dx=cosf(yaw),dz=sinf(yaw);
 auto turn=[&](P v){return P{v.x*dx+v.z*dz,v.y,v.z*dx-v.x*dz};};
 auto loc=[&](P v){return pos+turn(v)*.932f;};
 auto apply=[](const Joint& j,F v){return P{simd_dot(j.row[0],v),simd_dot(j.row[1],v),simd_dot(j.row[2],v)};};
 Joint j[15];
 float g=boat?4.f:clamp(run,0.f,1.f)*3;
 if(posing&&!boat)g=posing==5?1.f:posing==1?0.f:posing>=6?posing+2.f:posing+3.f;
 if(posing==5)phase=.034;
 auto anim=[&](int k,int b,int r){
   float q=k==4?cycle:k==0||k>=5?t*.19f:phase;q=(q-floorf(q))*48;
   int l=int(q)%48;
   return a.clips[k][l][b].row[r]*(1.f-(q-floorf(q)))+a.clips[k][(l+1)%48][b].row[r]*(q-floorf(q));
 };
 int f=int(g);float s=smooth(g-f);
 for(int i=0;i<15;i++)for(int r=0;r<3;r++)j[i].row[r]=anim(f,i,r)*(1.f-s)+anim(min(10,f+1),i,r)*s;
 auto draw=[&](auto &parts,auto &faces,bool bag){
   for(int i=0;i<parts.size();i++){
    auto p=parts[i].v;
    Joint m=j[1];
    if(!bag){
     auto z=a.bone[i].idx;auto w=a.weight[i];
     for(int r=0;r<3;r++)m.row[r]=j[z[0]].row[r]*w.x+j[z[1]].row[r]*w.y+j[z[2]].row[r]*w.z+j[z[3]].row[r]*w.w;
    }
    P v=apply(m,F{p[0],p[1],p[2],1});
    if(!bag&&p[1]>.896f&&p[1]<1.05f){float r=smooth((p[1]-.896f)/.077f);v.x-=p[0]*r*.145f;v.z-=p[2]*r*.18f;}
    P n=apply(m,F{p[3],p[4],p[5],0});
    a.out[i]={loc(v),turn(n),F{p[0],p[1],p[2],bag?27.f:26.f},V2{p[6],p[7]}};
   }
   if(bag){for(auto i:faces)vertices.push_back(a.out[i]);}
   else for(int i=0;i<faces.size();i+=3){
     float peak=parts[faces[i]].v[1]+parts[faces[i+1]].v[1]+parts[faces[i+2]].v[1];
     if(peak>3.032f&&peak<4.524f)continue;
     for(int k=0;k<3;k++)vertices.push_back(a.out[faces[i+k]]);
   }
 };
 vertices.reserve(vertices.size()+a.face.size()+a.pack.size()+a.inset.size()+1900);
 draw(a.man,a.face,false);

 draw(a.bag,a.pack,true);
 auto pose=[&](int i,P p){return apply(j[i],F{p.x,p.y,p.z,1});};
 shellCloth(loc,pose,t,phase,run,boat);
 renderPortrait(j,pos,yaw,t,run,boat);
 for(float side:{1.f,-1.f}){
   auto pt=[&](float x,float y,float z){return loc(apply(j[1],F{side*x,y,z,1}));};
   P loop[]={pt(.164,1.055,.187),pt(.238,1.132,.009),pt(.217,1.175,-.098),pt(.146,1.24,-.151),pt(.144,1.342,-.136),pt(.141,1.435,-.121),pt(.143,1.499,-.098),pt(.139,1.553,-.052),pt(.139,1.582,.031),pt(.142,1.567,.106),pt(.119,1.49,.217)};
   P across=turn(X);
   for(int i=1;i<11;i++){
    P l=loop[i-1],h=loop[i],d=unit(h-l);
    P width=unit(across-d*simd_dot(d,across));
    P normal=unit(cross3(d,width));
    float size=i<4?.014:.023;
    box((l+h)*.5,width*size,d*(simd_length(h-l)*.55),normal*.009,C(0x343032),23);
    for(float side:{-1.f,1.f})bar(l+width*side*size,h+width*side*size,.004,C(0x50443d));
    if(i==4||i==6)box((l+h)*.5+normal*.01,width*.027,d*.009,normal*.005,i==4?C(0xbc612e):C(0x171719));
   }
 }
 if(posing==6){
   auto cam=[&](P v){return loc(P{.033,1.698,-.167}+v);};
   box(cam(P{0,.064,0}),turn(X)*.035,Y*.023,turn(Z)*.036,C(0x232226));
   for(float h:{-.043f,.043f}){
     bar(cam(P{-.083,h,0}),cam(P{.083,h,0}),.028,C(0x171717));
   }
   for(float u:{-.059f,0.f,.059f})tube(cam(P{u,-.055,0}),cam(P{u,.052,0}),.049,.049,C(0x28272a),8);
   tube(cam(P{0,0,.026}),cam(P{0,0,-.139}),.052,.058,C(0x242225),24);
   for(float z:{-.126f,-.099f,-.072f,-.058f})tube(cam(P{0,0,z}),cam(P{0,0,z-.008f}),.06,.06,C(0x555455),24);
   tube(cam(P{0,0,-.14}),cam(P{0,0,-.146}),.047,.047,C(0x172842),24);
   tube(cam(P{0,0,-.149}),cam(P{0,0,-.150}),.058,0,C(0x18202b),36);
   tube(cam(P{0,0,-.151}),cam(P{0,0,-.152}),.049,0,C(0x182634),36,34);
   tube(cam(P{0,0,-.153}),cam(P{0,0,-.154}),.027,0,C(0x0d1523),36,34);
   tube(cam(P{0,0,-.155}),cam(P{0,0,-.156}),.015,0,C(0x070b14),12);
   box(cam(P{0,0,.032}),turn(X)*.077,Y*.045,turn(Z)*.016,C(0x202124));
   box(cam(P{0,0,.049}),turn(X)*.05,Y*.034,turn(Z)*.003,C(0x101c25));
   for(float h:{-.088f,-.044f})tube(cam(P{0,0,h}),cam(P{0,0,h-.002f}),.059,.0595,C(0x9a4a2d),36);
   bar(cam(P{.065,.044,0}),cam(P{.065,.064,0}),.016,C(0x5d6164));
   tube(cam(P{0,0,-.147}),cam(P{0,0,-.149}),.031,.031,C(0x233d47),22);
 }
 if(boat){
   float b=cycle*tau;
   P hand={.46,1.18f+.115f*cosf(b),-.31f-.26f*sinf(b)},rod=unit(P{.47,-1,.28f-.41f*sinf(b)});
   tube(loc(hand-rod*.56f),loc(hand+rod*1.41f),.021,.018,C(0x9d652c),10);
   tube(loc(hand+rod*.96f),loc(hand+rod*1.7f),.043,.093,C(0x653a1f),12,0,.21);
 }
}
