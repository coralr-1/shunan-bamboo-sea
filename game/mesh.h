#include <simd/simd.h>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
using namespace std;
using P=simd_float3;using F=simd_float4; using V2=simd_float2;
const float PI=M_PI,tau=2*PI;
P Y={0,1,0},X={1,0,0},Z={0,0,1},O={0,0,0},white={1,1,1};
float sat(float v){return clamp(v,0.f,1.f);}
float smooth(float v){v=sat(v);return v*v*(3-2*v);}
float mix(float a,float b,float t){return a+(b-a)*t;}
mt19937 rng(1701);
float R(float a=0,float b=1){return mix(a,b,rng()/4294967296.f);}
P dir(float a){return X*cosf(a)+Z*sinf(a);}
P unit(P a){return simd_normalize(a);}
P cross3(P a,P b){return simd_cross(a,b);}
P C(int k){return P{float(k>>16&255),float(k>>8&255),float(k&255)}/255.f;}
struct Vertex{P p,n;F c;V2 uv;V2 pad;};
vector<Vertex> vertices;
void vtx(P p,P n,P color,int mat=0,float u=0,float v=0){vertices.push_back({p,n,F{color.x,color.y,color.z,float(mat)},V2{u,v}});}
void quad(P a,P b,P c,P d,P color,int mat=0,P n=O){
 if(simd_length_squared(n)<.01)n=unit(cross3(b-a,d-a));
 vtx(a,n,color,mat,0,0);vtx(b,n,color,mat,1,0);vtx(c,n,color,mat,1,1);
 vtx(c,n,color,mat,1,1);vtx(d,n,color,mat,0,1);vtx(a,n,color,mat,0,0);
}
bool collectSolids=false;
namespace walkspace {
 void pipe(P,P,float,float,int);
 void block(P,P,P,P,int);
}
void tube(P a,P b,float ra,float rb,P col,int N=8,int m=0,float flatten=1,float folds=0,float offset=0){
 if(collectSolids)walkspace::pipe(a,b,ra,rb,m);
 P h=unit(b-a),d=unit(cross3(h,fabs(h.z)<.96?Z:X)),e=cross3(h,d);
 auto side=[&](float t,int s){
  P n=d*cosf(t)+e*sinf(t)*flatten;
  float f=1+folds*(cosf(8*t+offset+s*.44)+.43*sinf(13*t-offset));
  P p=(s?b:a)+n*(s?rb:ra)*f;
  vtx(p,unit(n+h*((ra-rb)/simd_length(b-a))+(d*sinf(t)-e*cosf(t))*(folds*5*sinf(8*t+s*.44+offset))),col,m,t/tau,s);
 };
 for(int i=0;i<N;i++){float t=i*tau/N,T=(i+1)*tau/N;side(t,0);side(T,0);side(T,1);side(T,1);side(t,1);side(t,0);}
}
void bar(P a,P b,float w,P col,int m=0){tube(a,b,w,w,col,5,m);}
void box(P p,P u,P v,P w,P col,int m=0){
 if(collectSolids)walkspace::block(p,u,v,w,m);
 for(int i=0;i<3;i++){for(int k:{1,-1}){
 P q=p+w*k;quad(q-u-v,q+u-v,q+u+v,q-u+v,col,m,unit(w)*k);}
 auto temp=u;u=v;v=w;w=temp;}
}
void leaf(P a,P b,float width,P col,int m=4){
 P w=unit(cross3(b-a,Y+X*.02))*width;
 P c=a*.58+b*.42+Y*width;
 vtx(a,Y,col,m);vtx(c+w,Y,col,m);vtx(b,Y,col,m);
 vtx(a,Y,col*.79,m);vtx(c-w,Y,col*.79,m);vtx(b,Y,col*.79,m);
}
void spray(P p,P d,P up,float size,P col){
 P a=p+up*(.68*size),b=a+d*size;quad(a,b,b-up*size,a-up*size,col,2,unit(up+d*.1));
}
void bamboo(P p,float H,float rad,P lean,int quality){
 P col=C(0x708849)*R(.66,1.08)+C(0x432808)*R(.0,.44);
 float curve=R(-.024,.024);
 if(collectSolids)walkspace::pipe(p,p+Y*H,rad,rad,1);
 auto at=[&](float t){return p+Y*(t*H)+lean*(t*t*.83+t*.17)+X*(H*curve*sinf(t*PI));};
 float shift=R(.02,.98),internode=R(.303,.461),hue=R(-.12,.12);
 col+=P{hue*.56f,hue*.34f,.012}; 
 // Stable local coordinates follow the curved culm and the internodes.
 const int sides=quality==2?10:quality?6:4;
 auto knot=[&](float a,float b,float sa=1,float sb=1){
  P p0=at(a),p1=at(b),axis=unit(p1-p0);
  P right=unit(cross3(axis,Z)),front=cross3(axis,right);
  auto tip=[&](int i,bool end){
    float angle=i*tau/sides;
    float t=end?b:a;
    P n=right*cosf(angle)+front*sinf(angle);
    float r=rad*(1.025-.84*t*t)*(end?sb:sa);
    vtx((end?p1:p0)+r*n,unit(n+axis*(sa-sb)*2.1f),col,1,float(i)/sides+shift*12.f,shift+H*t/internode);
  };
  for(int v=0;v<sides;v++){tip(v,0);tip(v+1,0);tip(v+1,1);tip(v+1,1);tip(v,1);tip(v,0);}
 };
 float from=0;
 if(quality==2){
  for(float u=1-shift;u*internode<3.6;u++){
   float mid=u*internode/H;
   if(mid>.0014f){knot(from,mid-.0012);knot(mid-.0012,mid,1,1.095);knot(mid,mid+.00089,1.095,1.008);from=mid+.00089;}
  }
 }
 int n=quality==2?6:quality?4:2;
 for(int i=0;i<n;i++)knot(mix(from,1.f,float(i)/n),mix(from,1.f,float(i+1)/n));
 // Alternating sheath scars and shade leaves on the younger shoots.
 if(quality==2){
   for(int j=1;j<=6;j++){
     float t=(j-shift)*internode/H;
     float a=shift*57+PI*j+.14*sin(j*3.);
     P f=dir(a),side=dir(a+PI*.5),start=at(t)+f*rad;
     if(j<=3&&shift>.647f){
       // A dry curved sheath curling away from the moist internode.
       auto flake=[&](float layer,float s){
         float radian=a+.93f*s*(1-.89f*layer);
         return at(t+(.28f*layer-.011f)/H)+dir(radian)*(rad*1.049f+.053f*layer*layer)
               -Y*(.16f*powf(layer,4.f)+.021f*s*layer)+side*(.053f*layer*layer);
       };
       for(int m=0;m<6;m++)for(int k=-2;k<2;k++){
         float lo=m/6.f,hi=(m+1)/6.f,s=.5f*k;
         quad(flake(lo,s),flake(hi,s),flake(hi,s+.5),flake(lo,s+.5),
              C(0x947852)*(.6f+shift*.19f+hi*.33f+.08f*cosf(k*4)),4,f);
       }
     }
     if(j%2&&shift>.39){
       P mid=start+f*.023+Y*.037;
       tube(start,mid,.012,.008,C(0x736442),5);
       tube(mid,mid+f*.009+Y*.024,.008,.001,C(0x948259),5);
     }
     if(j==4&&shift>.755){
       P bend=start+f*.32+Y*(.17+.27*shift);
       tube(start,bend,.0061,.0038,col*.86,4);
       for(int g=-1;g<=1;g++){
         P axis=unit(f+side*(g*.64)+Y*.113),tip=bend+axis*(.64-.137*abs(g));
         tube(bend,tip,.0038,.001,col*.9,3);
         for(int h=0;h<9;h++){
           float t=(h+1)*.098f;
           P base=bend+(tip-bend)*t;
           P end=base+(axis+side*(h%2?-.72:.65))*(.112+.049*sin(g*5+h*8+shift))-Y*(.036+t*.114);
           P crease=(base+end)*.5+Y*.028;
           leaf(base,crease,.014,C(0x789040)*(.84+.11*g));
           leaf(crease,end,.011,C(0x7d9940)*(.76+.18*t));
         }
       }
     }
   }
 }
 // At a broken node, a pair of small branches taper and dip under the leaf fans.
 if(quality>0&&shift<.64){
   float level=(floorf((2.21+shift*2.88)/internode)-shift)*internode/H;
   P origin=at(level);
   for(int side:{-1,1}){
    float a=shift*29+side*.66;
    P f=dir(a),b=origin+f*.32+Y*.23,tip=b+f*(.65+.24*side)-Y*.04;
    tube(origin,b,.009,.006,col*.81,4);
    tube(b,tip,.006,.0016,col*.83,3);
    for(int k=0;k<4;k++){
      float r=k*.23;
      P root=b+(tip-b)*r,axis=dir(a+(k%2?1:-1)*(.57-.24*r));
      P end=root+axis*(.39-.16*r)-Y*(.082+.14*r);
      tube(root,end,.003,.001,col,3);
      spray(root,axis-Y*(.26+.26*r),Y*.74+dir(a+1.57)*.65,.53-.16*r,C(0x87a846)*(.7+.24*r));
      if(quality==2)for(int v=0;v<5;v++){
       P leafBase=root+(end-root)*(.21*v);
       leaf(leafBase,leafBase+dir(a+side*(v%2?.63:-.54))*.158-Y*(.078+.016*v),.014,C(0x70963e)*(.8+.055*v));
      }
    }
   }
 }
 float angle=R(0,tau);
 for(int j=0;j<(quality==2?16:quality?10:6);j++){
 float t=R(.42,.988);
 if(j==0&&R()<.32)t=R(.23,.41);
 P base=at(t); float a=angle+j*2.39f, l=R(1.0,2.7)*(1-.48*t);
 P s=dir(a),end=base+(s+Y*R(.12,.74))*l;
 P c=C(0x91b443)*R(.65,1.12)*(t*.62+.48);
 if(!quality){
   tube(base,end,.012,.003,C(0x667339),3);
 }
 if(quality>0){
   P mid=base+(end-base)*.46+Y*(.146*l);
   tube(base,mid,.014,.009,C(0x637437),4);
   tube(mid,end,.009,.002,C(0x647433),3);
   if(quality==2&&t<.67){
    for(int i=0;i<4;i++){
     P start=mid+(end-mid)*(i*.24),side=dir(a+(i%2?.54:-.54));
     P q=start+side*.37-Y*.11;
     bar(start,q,.003,C(0x537033));
     for(int b=0;b<8;b++){
      P foot=start+(q-start)*(b*.117);
      P tip=foot+dir(a+(b%2?.75:-.75))*.192-Y*.12;
      leaf(foot,tip,.019,c);
     }
    }
   }
 }
 for(int k=0;k<(quality==2?4:quality?3:2);k++){
 P d=dir(a+R(-1,1))+Y*R(-.55,.18),up=Y*R(.4,1)+dir(a+1.57)*R(-.94,.94);
 spray(base+(end-base)*R(.31,1),d,up,R(.95,1.95),c*R(.78,1.14));
 }
 }
}
void crown(P p,float w,P col,int n=3){
 float a=R(0,tau);
 for(int j=0;j<n;j++){
 P d=dir(a+1.62*j)*w,h=Y*(w*R(.9,1.45))+dir(a+1.62*j+1.57)*w*R(-.35,.35);
 quad(p-d+h,p+d+h,p+d-h,p-d-h,col,6,Y);
 }
}
void tiled(P a,P b,P c,P d,float u0,float v0,float u1,float v1,P shade){
 P n=unit(cross3(b-a,d-a));if(n.y<0)n=-n;
 vtx(a,n,shade,21,u0,v0);vtx(b,n,shade,21,u0,v1);vtx(c,n,shade,21,u1,v1);
 vtx(c,n,shade,21,u1,v1);vtx(d,n,shade,21,u1,v0);vtx(a,n,shade,21,u0,v0);
}
void tower(){
 // Hexagonal galleries and square fretwork, after K03_217 and K03_218.
 const P wood=C(0x813a2a),rails=C(0xe9e1d4),dark=C(0x473b35),tiles=C(0x535760);
 const P red=C(0x8c3621),stone=C(0xa06652);
 for(int i=0;i<8;i++){
  float r=5.1f-i*.263;
  tube(Y*(i*.166-.18),Y*(i*.166),r,r,stone*.91,6,29);
  tube(Y*(i*.166),Y*(i*.166+.003),r,0,stone,6,29);
  P center=X*(6.47-.316*i)+Y*(i*.166-.084);
  box(center,X*.428,Y*.086,Z*1.83,stone,29);
  for(int k:{-1,1})box(center+Z*k*1.91+Y*.101,X*.41,Y*.16,Z*.128,rails,22);
 }
 tube(Y*1.162,Y*1.17,3.55,0,rails,6,22);
 for(int j=0;j<8;j++){
 float y=1.17+2.56*j,r=2.96-j*.059,w=r+1.04+(j==5?.66:j==7?.46:0);
 float inset=j?r*.773:3.27;
 for(int k=0;k<6;k++){
  P d=dir((k-.5)*tau/6),e=dir((k+.5)*tau/6);
  P right=unit(e-d),out=unit(e+d),center=Y*y+out*(inset*.866025f);
  for(int side:{-1,1}){
    P pillar=center+right*(inset*.467*side);
    tube(pillar+Y*.01,pillar+Y*2.56,.126,.114,wood,12,23);
    tube(pillar,pillar+Y*.205,.165,.161,stone,8,22);
    tube(pillar+Y*2.11,pillar+Y*2.29,.135,.194,red,8,23);
  }
  if(j==0&&k==0){
   for(int side:{-1,1}){
    P stile=center+right*side*1.215;
    box(stile+Y*1.22,right*.278,Y*1.23,out*.123,wood,23);
    for(int u=0;u<2;u++)box(stile+Y*(.66+u*1.05)+out*.132,right*.213,Y*.463,out*.027,C(0x65231a),23);
    box(center+right*side*.903+Y*1.15,right*.068,Y*1.18,out*.21,red,23);
   }
   box(center-out*2.36+Y*1.13,right*1.63,Y*1.39,out*.18,C(0x281b15),23);
   for(float side:{-1.f,1.f}){
     P panel=center+right*side*1.219+out*.182;
     for(int m=-2;m<=2;m++)box(panel+Y*1.63+right*(m*.091),right*.012,Y*.415,out*.022,C(0xa65235),23);
     for(int m=-2;m<=2;m++)box(panel+Y*(1.63+m*.146),right*.232,Y*.012,out*.024,C(0xb05943),23);
     for(int m:{0,1})box(panel+Y*(.3+m*.663),right*.233,Y*.022,out*.036,C(0x984236),23);
     box(center-out*1.21+right*.914*side+Y*1.09,right*.08,Y*1.1,out*1.17,dark*.54,23);
     bar(center+right*.981*side+out*.198+Y*.88,center+right*.981*side+out*.198+Y*1.162,.021,C(0xb69460));
   }
   box(center+Y*2.26,right*1.69,Y*.33,out*.211,red,23);
   continue;
  }
  box(center+Y*1.264,right*inset*.47,Y*1.274,out*.09,dark*.54,23);
  box(center+Y*.429+out*.092,right*inset*.45,Y*.408,out*.064,red,23);
  for(int n=-5;n<=5;n++){
    float rr=inset*.084;
    box(center+Y*1.506+right*(n*rr)+out*.112,right*.027,Y*.71,out*.041,wood,23);
  }
  for(float h:{.87f,1.81f,2.14f,2.34f})
    box(center+Y*h+out*.11,right*inset*.48,Y*.042,out*.06,wood,23);
  box(center+Y*2.293+out*.146,right*inset*.41,Y*.107,out*.034,rails*.76,22);
  for(int n=-6;n<=6;n++)box(center+Y*2.293+out*.185+right*(n*inset*.064),right*.015,Y*.107,out*.013,red);
 }
 if(!j)continue;
 tube(Y*(y-.175),Y*y,w,w,wood,6,23);
 tube(Y*(y-.18),Y*(y-.178),w,0,rails*.99,6,22);
 tube(Y*y,Y*(y+.017),w,0,C(0xba8660),6,23);
 for(int k=0;k<6;k++){
  P d=dir((k-.5)*tau/6),e=dir((k+.5)*tau/6);
  P right=unit(e-d),out=unit(e+d),center=Y*(y+.434)+(d+e)*w*.5;
  box(center,right*w*.49,Y*.418,out*.054,rails,22);
  P face=center+out*.07;
  for(int n:{-1,1}){
    P mid=face+right*(n*w*.24);
    for(int h:{-1,1}){
      box(mid+Y*(.324*h),right*w*.228,Y*.022,out*.025,red,23);
      box(mid+right*(w*.221*h),right*.026,Y*.328,out*.023,red,23);
      box(mid+Y*(.189*h),right*w*.203,Y*.014,out*.016,red,23);
    }
    for(int v=-3;v<=3;v++){
     box(mid+right*(w*.053*v),right*.014,Y*(v%2?.312:.232),out*.017,wood,23);
    }
  }
  for(float h:{-.404f,.397f}){
    box(face+Y*h,right*w*.506,Y*.054,out*.079,wood,23);
  }
  for(int b:{0,1}){
   P pin=Y*y+w*(d+(e-d)*(.5*b));
   box(pin+Y*.442,right*.055,Y*.477,out*.087,red,23);
   box(pin+Y*.929,right*.073,Y*.042,out*.106,dark,23);
  }
  for(int s:{-1,1}){
    P pillar=face+right*(s*w*.43);
    bar(pillar+Y*.396,pillar-Y*.41,.029,wood,23);
    for(int h:{-1,1})
      box(pillar-right*(s*w*.191)+Y*(h*.248)+out*.023,right*w*.174,Y*.009,out*.009,wood,23);
    // Mitred trim on the gallery and underside of each balcony.
    P prop=Y*(y-.173)+out*(r*.694)+right*(r*.329*s);
    bar(prop+out*.221-Y*.021,prop-Y*.367,.058,wood,23);
    box(prop-Y*.098,right*.083,Y*.064,out*.263,red,23);
  }
  box(face-Y*.585,right*w*.514,Y*.025,out*.072,dark,23);
  for(int m=0;m<8;m++){
   P v=d+(e-d)*(m/8.f);bar(Y*(y-.22)+r*v,Y*(y-.19)+w*v,.053,dark,23);
  }
 }
 }
 P tip=Y*25;
 for(int k=0;k<6;k++){
  P d=dir((k-.5)*tau/6),e=dir((k+.5)*tau/6);
  auto roof=[&](float f,float t){return tip+(d+(e-d)*f)*(4.74*t)+Y*(-5.5*t+2.17*t*t+powf(fabs(2*f-1),5)*.64*t*t*t);};
  for(int i=0;i<38;i++)for(int j=0;j<9;j++){
   float f=i/38.f,t=j/9.f,F=(i+1)/38.f,T=(j+1)/9.f;
   if(j)tiled(roof(f,t),roof(f,T),roof(F,T),roof(F,t),f*2,t*2,F*2,T*2,tiles*R(.84,1.1));else quad(roof(f,T),roof(F,T),tip,tip,tiles,0,Y);
   bar(roof(f,t),roof(f,T),i==0?.1:.027,tiles*1.22);
   if(j==8)bar(roof(f,1),roof(F,1),.107,wood);
  }
 }
 tube(tip,tip+Y*5,.066,.016,dark);
 for(int i=1;i<5;i++){
   P ring=tip+Y*(1.55+i*.69);
   tube(ring,ring+Y*.074,.095,.086,dark);
 }
 for(int i=0;i<6;i++)bar(tip+Y*3.1,tip+Y*3.65+dir(i*tau/6)*.226,.016,dark);
 for(int i=0;i<6;i++)tube(tip+Y*(.3*i),tip+Y*(.3*i+.21),.34-i*.034,.16,dark);
}
void hut(P origin){
 P red=C(0x743c28),black=C(0x343b3c),base=C(0xae9380);
 tube(origin-Y*.32,origin,2.1,2.1,base,6);tube(origin,origin+Y*.006,2.1,0,base,6);
 for(int j=0;j<6;j++){
 P u=dir(j*PI/3),v=dir((j+1)*PI/3);
 P foot=origin+u*1.67;
 bar(foot,foot+Y*2.85,.109,red);
 for(int i=0;i<4;i++)bar(foot+Y*(2.14+.15*i),origin+v*1.67+Y*(2.14+.15*i),.071,red);
 if(j!=2&&j!=3){
 bar(foot+Y*.83,origin+v*1.67+Y*.83,.066,red);
 for(int i=0;i<13;i++)bar(foot+(v-u)*1.67*i/13.,foot+(v-u)*1.67*i/13.+Y*.84,.034,red);
 }
 auto at=[&](float a,float r){return origin+(u+(v-u)*a)*r*2.47+Y*(4.4-3.54*r+1.75*r*r+.59*powf(abs(2*a-1),5)*r*r*r);};
 for(int i=0;i<26;i++)for(int k=0;k<8;k++){
 float a=i/26.f,b=(i+1)/26.f,r=k/8.f,s=(k+1)/8.f;
 if(k)tiled(at(a,r),at(a,s),at(b,s),at(b,r),a,r,b,s,black);else quad(at(a,s),at(b,s),at(a,0),at(a,0),black,0,Y);
 bar(at(a,r),at(a,s),i==0?.076:.025,C(0x555653));
 if(k==7)bar(at(a,s),at(b,s),.08,red);
 }
 }bar(origin+Y*4.2,origin+Y*4.91,.094,black);
}
