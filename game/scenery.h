struct Model{Buf buf=nil;int count=0;P center=O;float size=0;bool background=false;};
Model freeze(P center,float size){
 Model m={vertices.empty()?nil:upload(),int(vertices.size()),center,size};vertices.clear();return m;
}
vector<Model> architecture;
vector<pair<P,float>> openAreas;
P cedar=C(0x743c26),plaster=C(0xe4ddca),charcoal=C(0x353942),stone=C(0x967862),fence=C(0x894327),brass=C(0xd4a15b);
void clearGround(P center,float r){openAreas.push_back({center,r});}
void translate(int k,P p,float sz=1){
 for(int i=k;i<vertices.size();i++)vertices[i].p=p+vertices[i].p*sz;
}
void lantern(P t,float r){
 P v=Y*r;bar(t,t-v*.9,.014,charcoal);t-=v*1.35;
 tube(t-v*.67,t-v*.4,.65*r,.95*r,C(0xa41f0a),14);
 tube(t-v*.4,t+v*.45,.95*r,.95*r,C(0xff4319),18,10,.98,.05);
 tube(t+v*.45,t+v*.74,.95*r,.56*r,C(0xca3110),14);
 for(int i:{-1,1})bar(t+v*(.65*i),t+v*(.76*i),.57*r,brass);
 bar(t-v*.72,t-v*1.52,.045*r,C(0xde3420));
}
void roof(P p,P right,float w,float l,float h){
 P f=lateral(right);
 auto surf=[&](float x,float z){
 float curl=powf(abs(x),5)*z*z;
 return p+right*x*(w*(.9+.10*abs(z)))+f*l*z+Y*h*(1.-1.57*abs(z)+.57*z*z+.32*curl);};
 int N=int(w*6)+8;
 for(int k=0;k<N;k++)for(int j=-5;j<5;j++){
 float x=2.f*k/N-1,b=x+2.f/N,z=j*.2f;
 P a=surf(x,z),c=surf(x,z+.2);
 tiled(a,c,surf(b,z+.2),surf(b,z),x*w*.43,abs(z)*l*.43,b*w*.43,abs(z+.2)*l*.43,charcoal*R(.87,1.18));
 bar(a,c,.052,C(0x555458));
 if(j==-5||j==4){float v=j==-5?-1:1;P lip=surf(x,v);
  bar(lip-Y*.106,surf(b,v)-Y*.106,.115,cedar,23);
  tube(lip-f*v*.08,lip+f*v*.092,.073,.072,C(0x505054),8,23);
  tube(lip+f*v*.092,lip+f*v*.096,.067,0,C(0x333333),8,23);
  if(k%2==0)bar(lip-Y*.21,lip-f*v*.89-Y*.113,.072,cedar,23);}
 if(k==0||k==N-1){float u=k?1:-1;bar(surf(u,z),surf(u,z+.2),.135,charcoal);}
 }
 bar(surf(-1,0)-right*.44,surf(1,0)+right*.44,.145,charcoal);
}
// Do not put inferred buildings or continuous railings across a junction.
bool crossingTrail(P a,P b,float margin){
 int n=max(1,int(ceilf(hd(a,b)/.32f)));
 for(int i=0;i<=n;i++)if(nearRoad(a+(b-a)*(float(i)/n)).dist<margin)return true;
 return false;
}
P freePlot(P p,float radius){
 if(nearRoad(p).dist>radius)return p;
 for(int k=1;k<=28;k++)for(int j=0;j<20;j++){
   P q=p+dir(j*tau/20)*k;
   if(nearRoad(q).dist>radius&&coast(q)>radius*.72f)return on(q);
 }
 return p;
}
void house(P p,P u,float w,float l,int floors,bool temple=false){
 if(walkspace::owner>=21)p=freePlot(p,hypotf(w,l)+1.16f);
 P f=lateral(u);clearGround(p,hypotf(w,l)+.6);
 box(p-Y*2,u*(w+.22),Y*2.15,f*(l+.31),stone,14);
 for(int i=0;i<floors;i++){
 P a=p+Y*(i*3.47);
 box(a+Y*1.55,u*(w-.63),Y*1.55,f*(l-.76),temple?C(0xab441f):plaster,22);
 box(a+Y*3.09,u*w,Y*.16,f*l,cedar);
 for(int s:{-1,1}){
  P face=a+f*s*(l-.73);
  int n=max(3,int(w));
  for(int j=0;j<=n;j++){
   P post=a+f*s*l+u*w*(2.f*j/n-1);
   tube(post,post+Y*3.11,.137,.116,cedar,12,23);
   tube(post,post+Y*.33,.19,.175,C(0x817566),8,22);
   for(int g=0;g<3;g++){
    box(post+Y*(2.49+.167*g),u*(.21+.151*g),Y*.086,f*(.15+.116*g),g==1?fence:cedar,23);
   }
   if(i>0&&j<n){
     P p=post+u*(w/n);
     for(float h:{.12f,.8f})box(p+Y*h,u*(w/n),Y*.048,f*.062,cedar,23);
     for(int t=-4;t<5;t++)box(p+u*(w/n*.201*t)+Y*.45,u*.025,Y*.348,f*.031,fence,23);
   }
   if(j==n)continue;
   P b=face+u*(w*((2.f*j+1)/n-1)*.84);
   box(b+Y*1.54,u*(w/n*.78),Y*1.04,f*.047,C(0x302725));
   for(int k=-3;k<=3;k++)bar(b+u*(k*.22*w/n)+Y*.53+f*s*.066,b+u*(k*.22*w/n)+Y*2.55+f*s*.066,.028,cedar);
   for(float h:{.53f,1.25f,2.19f,2.54f})box(b+Y*h+f*s*.072,u*(w/n*.8),Y*.037,f*.032,cedar,23);
   box(b+Y*.442+f*s*.09,u*(w/n*.86),Y*.061,f*.136,stone,22);
   for(int z=-2;z<=2;z++)for(int k:{-1,1}){
     P center=b+u*(w/n*.26*z)+Y*2.36+f*s*.097;
     bar(center-u*.128,center+Y*k*.125,.013,fence,23);
     bar(center+u*.128,center+Y*k*.125,.013,fence,23);
   }
   if(temple||j%3==0)lantern(post+Y*3.03+f*s*.4,.286);
  }
  bar(a-u*w+Y*2.83+f*l*s,a+u*w+Y*2.83+f*l*s,.14,cedar);
 }
 if(temple||i==floors-1)roof(a+Y*3.12,u,w+1.05,l+.97,temple?1.69:1.04);
 }
}
void gate(P p,P u,bool large=true){
 P f=lateral(u);
 for(int s:{-1,1}){
  P q=p+u*s*4.55;
  box(q-Y*.53,u*.6,Y*1.08,f*.64,stone,14);
  tube(q,q+Y*6.86,.39,.29,cedar,12);
  for(float y:{.62f,4.92f,6.1f})bar(q+Y*y,q+Y*(y+.17),.43,brass);
  for(int j:{-1,1})lantern(q+f*1.47*j+Y*5.58,.44);
  if(large){
    P a=q+u*s*3.68;bar(a-Y*2,a+Y*4.48,.29,cedar);
    roof(q+u*s*1.94+Y*4.4,u,2.52,2.09,1.72);
    bar(q+Y*4.09,a+Y*4.09,.21,cedar);
  }
 }
 for(float y:{5.16f,6.09f})bar(p-u*4.84+Y*y,p+u*4.84+Y*y,.23,cedar);
 box(p+Y*5.64,u*2.22,Y*.616,f*.36,C(0x242e29));
 for(int s:{-1,1})bar(p-u*2.26+Y*(5.64+.62*s),p+u*2.26+Y*(5.64+.62*s),.052,brass);
 roof(p+Y*6.43,u,6.47,2.84,2.21);clearGround(p,9.5);
}
#include "details.h"
void boulder(P p,float r){
 P c=C(0x87593e)*R(.7,1.08);float h=r*R(.32,.65);
 tube(p-Y*h,p+Y*h,r*1.19,r*.86,c,8,14,.82,.127);
 tube(p+Y*h,p+Y*(h+.17*r),r*.86,0,c*.83,8,14,.82,.12);
}
#include "falls.h"
P offset(P p,P dir,float dist){P a=p+dir*dist; a.y=mix(elev(a),p.y,.66);return a;}
P dirAt(int i){
 int k=indexPOI[i];auto &e=edges[inc[k][0]];
 return norm(e.d)*(e.a==k?1:-1);
}
vector<P> moored;
void maple(P foot,float height,bool red){
  P trunk=C(0x433126);
  tube(foot-Y*2.7,foot+Y*height*.62,.202,.081,trunk,8);
  for(int j=0;j<16;j++){
   P f=dir(j*2.4);
   P a=foot+Y*(height*R(.31,.56));
   P b=foot+Y*(height*R(.58,.98))+f*height*R(.18,.48);
   bar(a,b,.054,trunk);
   P col=C(red?(j%2?0xa74020:0xc07b2e):j%2?0x5c7e38:0x84a344)*R(.7,1.14);
   for(int i=0;i<8;i++){
     P u=dir(R(0,tau));
     P p=b+(u*R(.22,.81)+Y*R(.02,.71))*(height*.19);
     bar(b,p,.014,trunk);
     spray(p,u+Y*.27,Y,1.63,col);spray(p,-u+Y*.44,lateral(u),1.26,col);
     for(int g=0;g<15;g++){
       P m=p+dir(R(0,tau))*R(.12,.75)+Y*R(-.26,.36);
       leaf(m,m+dir(R(0,tau))*.198+Y*R(-.09,.12),.065,col*R(.71,1.13));
     }
   }
  }
}
#include "landmarks.h"
#include "courtyards.h"
#include "gatekeeper.h"
#include "longyin.h"
#include "valley.h"
#include "westgate.h"
void architectureSetup(){
 lettering();vertices.clear();walkspace::begin();
 for(int i=0;i<marks.size();i++){
  walkspace::owner=i; rng.seed(i+1234);P p=marks[i],f=dirAt(i),u=lateral(f);
  clearGround(p,6);
  if(i!=13&&i!=17&&i!=0&&i!=20&&i!=19&&i!=6&&i!=8&&i!=9&&i!=11&&i!=10&&i!=25){
    float size=widthFor(edges[inc[indexPOI[i]][0]].kind);
    P post=p+u*(size+.68)+f*3.6;
    if(nearRoad(post).dist>size+.21){
     for(float j:{-.87f,.87f})bar(post+u*j-Y*2.88,post+u*j+Y*1.75,.071,cedar);
     sign(post+Y*1.54,u,1.19,i);clearGround(post,1.62);
    }
  }
  if(i==6){
   P a=offset(p,-X,12);a.y=p.y+.14;int k=vertices.size();walkspace::transform=1;tower();walkspace::transform=0;translate(k,a);clearGround(a,21);sign(a+Y*3.425+X*3.13,-Z,1.22,6,2);
   house(offset(p,Z,17),X,5,3.8,1);
   P plaza=a-Y*.12;
   box(plaza-Y*1.584f,X*8.74,Y*1.63,Z*8.72,stone,30);
   for(int k=-3;k<=3;k++){
      auto q=plaza+X*9.39+Z*(k*1.06);
      box(q-Y*.144,X*.72,Y*.143,Z*.53,stone,30);
   }
   for(float side:{-1.f,1.f}){
     guardian(plaza+X*6.86+Z*(side*2.39),side);
     P tree=on(a+X*4.68+Z*(side*3.48));
     maple(tree,5.82,false);
     for(int b=0;b<23;b++){
       P m=tree+dir(b)*R(.13,1.08);m.y=plaza.y+.073;
       spray(m,dir(b)+Y*.42,Y,R(.52,1.08),C(0x738a39)*R(.57,1.04));
     }
   }
   for(int j:{-1,1}){
    for(int k=0;k<14;k++){
      P q=plaza+X*(k*1.26-8.25)+Z*j*8.87;
      box(q,X*.63,Y*.16,Z*.26,stone,14);
      if(k%4==0){
        tube(q+Y*.136,q+Y*.58,.316,.48,C(0x965237),10);
        for(int b=0;b<13;b++)spray(q+Y*.535,dir(b)*.74+Y*R(.21,.89),Y,R(.49,1.18),C(0x62912c));
      }
    }
   }
   for(int j=0;j<21;j++){
     P t=a+dir(.38+j*.257)*R(9.8,17.1);
     if(nearRoad(t).dist>4.7)maple(on(t),R(3.21,6.1),j%4==0);
   }
   for(float dz:{-5.7f,5.7f}){
     P p=plaza+X*7.86+Z*dz;
     tube(p,p+Y*2.1,.23,.162,charcoal);
     box(p+Y*2.12,X*.221,Y*.341,Z*.221,C(0xebbd77),10);
     tube(p+Y*2.47,p+Y*2.83,.47,.03,charcoal);
   }
  }else if(i==0||i==20||i==13){
   if(i==13)longyin(p,u);
   else if(i==0)westEntrance(p,f);
   else {gate(p,u);for(int d:{-1,1})sign(p+Y*5.64+f*d*.41,u,2.23,i);}
   if(i==13){
    for(int k:{-1,1})house(on(p+u*13*k+f*18.06),f,6.65,4.23,1,true);
    P courtyard=on(p+f*29.76);
    P temple=on(courtyard-u*13.65+f*6.8);
    hall(temple,f);
    for(int k:{-1,1}){
     P corner=on(p+u*k*5.25+f*24.76);
     clearGround(corner,6.6);
     if(k==1)censer(corner);
     for(int n=2;n<4;n++){
       if(k==1&&n==2)continue;
       P q=on(p+u*k*5.48+f*(n*7+9.56));
       tube(q,q+Y*2.12,.093,.076,cedar,9,23);
       lantern(q+Y*2.24,.227);
     }
    }
   }else if(i==20)house(offset(p,u,15),f,6,3,1);
  }else if(i==19){ // No verified front elevation for the north gate.
   hut(offset(p,u,7));clearGround(p+u*7,4);
  }else if(i==1||i==2){
   if(i==2){
    for(int j:{-1,1}){
     P foot=on(p-u*7+f*j*4.67);
     wovenShade(foot);clearGround(foot,4.5);
    }
   }
   for(int k=0;k<3;k++){
    P a=freePlot(offset(p,u,11)+f*((k-1)*13),8.64f);P panel=unit(f+u*(.24*(k-1)));P s=lateral(panel);
    clearGround(a,8);
    box(a-Y*1.8,panel*6.53,Y*1.92,s*4.33,stone,14);
    box(a+Y*1.96,panel*6.32,Y*1.92,s*3.41,i==2?plaster:C(0x273c35),22);
    if(i==2){
     P window=a+Y*1.823+s*3.51;
     box(window,panel*5.51,Y*1.377,s*.064,C(0x273c35),25);
     for(int m=-5;m<=5;m++)box(window+panel*m*1.058+s*.073,panel*.046,Y*1.388,s*.053,charcoal);
     box(window+s*.079,panel*5.64,Y*.064,s*.078,charcoal);
    }
    for(int j=-16;j<=16;j++){P b=a+panel*j*.39-s*3.75;bar(b,b+Y*4.16,.098,i==2?stone:cedar);}
    box(a+Y*4.04,panel*7.1,Y*.16,s*4.69,charcoal);
   }
  }else if(i==5||i==22){
   for(int k:{-1,1}){
    P b=p+across*(6.85*k);bar(b-Y*4,b+Y*6.25,.32,cedar);
    for(float d:{-6.f,6.f}){
      P post=b+rail*d;
      if(nearRoad(post).dist<1.1)post+=norm(post-nearRoad(post).q)*1.17;
      bar(post-Y*4,post+Y*6.25,.32,cedar);
    }
   }
   roof(p+Y*6.11,rail,8,7.88,2.44);clearGround(p,13);
  }else if(i==9){
    auto d=norm(pts[ways[edges[inc[indexPOI[9]][0]].lane].nodes[1]]-p);
    redGrotto(p,d);
  }else if(i==10){
    int first=vertices.size();
    walkspace::transform=2;fort(p-Z*6.64);walkspace::transform=0;
    clearGround(p+fortAxis*6.64,10.5);
    for(int k=first;k<vertices.size();k++){
       auto &v=vertices[k];v.p=p+fromFort(v.p-p);v.n=fromFort(v.n);
    }
  }else if(i==25){
    P a=offset(p,-Z,6.53);a.y=p.y-.22;house(a,X,5.9,2.48,1,true);
    sign(a+Z*2.87+Y*2.34,X,1.21,i);
  }else if(i==17||i==3){
    if(i==17)entry(on(p+f*21),u,i);
    P a=p+u*(i==17?22:14);
    if(i==17)a+=f*3;
    for(int s=1;s<6;s++)clearGround(p+u*5*s,6.8);a.y=p.y-(i==17?1.18:.81);cascade(a,u,i==17);
    P b=offset(p,-u,i==17?14.0:6.5);hut(b);clearGround(b,5);
  }else if(i==8){
   bambooCircle(p);
  }else if(i==4){
   curvedLookout(p);
  }else if(i==15){
    glassSpur(p);
  }else if(i==12||i==18||i==11){
   float best=1e6;P q=p;
   for(int k=0;k<96;k++)for(int r=4;r<135;r+=2){
    P a=p+dir(k*tau/96)*r;
    if(coast(a)<-5.f&&nearRoad(a).dist>7&&r<best){q=a;best=r;break;}
   }
   if(best>=1e5){fprintf(stderr,"Missing dock %d. Check route vs lake mask.\n",i);moored.push_back(O);}
   if(best<1e5){
    P n=norm(q-p),a=lateral(n);q.y=waterY(q)+.05;
    P end=q-n*4+Y*.38;
    for(float k=.38;k<best-1;k+=.57){
     P o=p+(end-p)*(k/(best-4));box(o,a*1.22,Y*.123,n*.284,C(k>3?0xa57a49:0x9b6d48));
     if(fmodf(k,3)<.57)for(int j:{-1,1})bar(o+a*j*1.13-Y*8,o+a*j*1.13+Y*.28,.076,cedar);
    }
    for(int j=2;j<best;j+=3)clearGround(p+n*j,3.5); moored.push_back(q);
    clearGround(q,12);clearGround(p,13);
    for(int k=0;k<65;k++){
     P a=q+dir(k*2.41)*R(16,87);if(coast(a)<-6&&nearRoad(a).dist>8){a.y=q.y;raft(a,0);awning(a);if(k>10)break;}
    }
    fprintf(stderr,"pier %d: %.1f m\n",i,best);
   }
   if(i==11){
     P n=X,a=Z;
     P b=p+n*18.6+a*11;b.y=q.y+.64;
     house(b,a,5.38,2.67,1);
     roof(b+Y*3.4+n*2.7,n,2.42,3.01,1.52);
     for(int s:{-1,1}){P post=b+n*4.33+a*(2.43*s);bar(post-Y*.25,post+Y*3.42,.13,cedar);lantern(post+Y*3.36+n*.35,.27);}
     house(b+a*9.76,a,3.81,2.82,2);
     hut(b+a*17+n*1.25);
     for(int k=0;k<69;k++)box(b-a*11+a*(k*.429)+n*3.69-Y*.19,a*.21,Y*.172,n*1.24,C(0x925834)*R(.75,1.12));
     for(int j=0;j<13;j++){P t=b-a*11+a*(j*2.4)+n*4.8;bar(t-Y*9,t,.103,cedar);}
     auto &lane=ways[edges[inc[indexPOI[11]][0]].lane].nodes;
     auto it=find(lane.begin(),lane.end(),indexPOI[11]);P walk=norm(pts[it!=lane.begin()?*(it-1):*(it+1)]-p);
     P gate=on(p+walk*16);
     lakeGate(gate,lateral(walk));
   }else house(offset(p,-u,19),f,6,3.9,2);
  }else if(i==21||i==23||i==24||i==27||i==28){
   for(int j=-2;j<=2;j++)house(offset(p,u*(j%2?-1:1),10)+f*j*15,f,6,4,1+(j==1));
  }else if(i==16){hut(offset(p,u,8));}
  architecture.push_back(freeze(p,160));
 }
 walkspace::owner=29;
 for(int i=0;i<13;i++){
  P b=rope(postT[i],0);P foot=on(b)-Y*1.9;
  if(i&&i<12){
   tube(foot,b-Y*.39,.79,.38,C(0x595b52),10);
   box(b-Y*.38,across*4.16,Y*.16,rail*.58,charcoal);
   for(int s:{-1,1})bar(b-Y*3.4,b+across*s*3.45-Y*.57,.15,charcoal);
  }
  if(i<12)for(int s:{-1,1})for(int k=0;k<24;k++){
   auto pt=[&](int a){return rope(mix(postT[i],postT[i+1],a/24.f),s);};
   bar(pt(k),pt(k+1),.038,charcoal);
  }
  architecture.push_back(freeze(b,212));
 }
 int bridgeCount=0;bool valleyBuilt=false;float section=0;
 for(auto &e:edges){
  if(e.kind<=2)continue;
  walkspace::owner=30+int(&e-edges.data());
  P a=pts[e.a],d=e.d,u=lateral(d);float w=e.width;
  bool flower=[waynames[e.lane][0] isEqualToString:@"花溪谷"];
  bool valley=[waynames[e.lane][0] isEqualToString:@"忘忧谷溯溪"];
  if(valley&&!valleyBuilt){valleyEntry(a+d*9.5,norm(d));valleyBuilt=true;}
  // The railing follows the outside of each bend, including the westbound hairpins.
  P joinA=u,joinB=u;
  if(e.kind==5){
    auto miter=[&](int at){
      for(int edge:inc[at]){
        auto &other=edges[edge];
        if(&other!=&e&&other.lane==e.lane){
          P v=lateral(other.d);
          return (u+v)/max(.81f,1+simd_dot(u,v));
        }
      }
      return u;
    };
    joinA=miter(e.a);joinB=miter(e.b);
  }
  auto rimPoint=[&](float t,float side){
    return a+d*(e.L*t)+(joinA*(1.f-t)+joinB*t)*side;
  };
  if([waynames[e.lane][0] isEqualToString:@"青云长廊"]){
    P a0=a-Y*.127,b=a+d*e.L-Y*.127;
    box((a0+b)*.5,u*w,Y*.175,unit(d)*simd_length(b-a0)*.5,C(0x88aaad),17);
    for(int k:{-1,1}){
     P one=a+u*(k*w);
     int segments=max(1,int(ceil(e.L/1.26)));
     for(int j=0;j<segments;j++){
       P m=one+d*(e.L*j/segments),t=m+d*(e.L/segments);
       if(crossingTrail(m,t,.87))continue;
       walkspace::insert(walkspace::span(m+Y*.48,t+Y*.48,.028,.48));
       quad(m,m+Y*.961,t+Y*.961,t,C(0x557a7a),18,u);
     }

    }
  }
  bool glass=e.lane==skyway&&section>829&&section<930;
  if(e.lane==skyway){
   P color=glass?C(0x3c847e):C(0xa85932);
   float step=e.L/ceil(e.L/.26);
   if(glass){
    for(int k=-3;k<=3;k++)bar(a+u*(k*.5)+Y*.006,a+d*e.L+u*(k*.5)+Y*.006,.022,C(0x448483));
    for(int j=0;j<5;j++){P b=a+d*(e.L*j/5)+Y*.008;bar(b-u*1.55,b+u*1.55,.029,C(0x3e797b));}
   }
   for(float h=0;h<e.L-.001;h+=step){
    P o=a+d*(h+step*.5);
    box(o-Y*.092,u*(w+.15),Y*.091,unit(d)*(.5*step+.013),color*R(.9,1.08),glass?17:0);
   }
   for(int side:{-1,1}){
    P left=a+side*u*w;
    if(u.z*side>0&&hd(a+d*(.5*e.L),marks[8])<5)continue;
    P c=glass?C(0x41837a):C(0x8e5439);
    bar(left-Y*.24,left+d*e.L-Y*.24,.164,c);
    for(float t=0;t<e.L;t+=.28){
      P post=left+d*t;if(nearRoad(post).dist<.81f)continue;bar(post,post+Y*.98,.018,c);
    }
    if(int(section/14)!=int((section+e.L)/14)){
     P bottom=left;bottom.y=native(bottom)-1.2;
     bar(bottom,left,.18,charcoal);bar(left-Y*3,a-d*.1,.103,charcoal);
    }
   }
   section+=e.L;
  }
  if(e.kind==4||e.kind==5||flower||valley){
   for(int side:{-1,1}){
    if((e.kind==5||valley)&&side<0)continue;
    int n=ceil(e.L/2.5);
    for(int j=0;j<n;j++){
     P p=a+d*(e.L*j/n)+u*side*(w+.14),q=p+d*(e.L/n);
     if(e.kind==5){
       p=rimPoint(float(j)/n,w+.14);q=rimPoint(float(j+1)/n,w+.14);
       if(hd(p,marks[11])<5.4)continue;
     }
     if(crossingTrail(p,q,.83f))continue;
     if(valley&&hd(p,pts[ways[e.lane].nodes.front()]+d*9.5)<3.1)continue;
     if(e.lane==redPath&&hd(p,marks[15])<3.86)continue;
     if(e.lane==skyway&&u.z*side>0&&hd(p+d*(.5*e.L/n),marks[8]+Z*1.6)<2)continue;
     P c=e.lane==skyway?(glass?C(0x41837a):C(0x9e5e3a)):e.kind==4?C(0x635042):fence;
     if(e.kind==5){
       P mid=(p+q)*.5;
       P line=unit(q-p);
       float half=simd_length(q-p)*.51;
       P red=C(0xa65231);
       // Rectangular openings at staggered heights on the cliff parapet, J03_1027
       box(mid+Y*.114,line*half,Y*.294,u*.115,red*.81,14);
       for(int l=0;l<3;l++){
         P c=p+(q-p)*((l+.5f)/3);
         box(c+Y*.451,line*(half/3),Y*.062,u*.117,red*R(.72,1.12),14);
         box(c+Y*.767,line*(half/3),Y*.063,u*.117,red*R(.85,1.08),14);
         box(c+Y*.607,line*(half*.161),Y*.118,u*.115,red,14);
       }
       box(mid+Y*.864,line*half,Y*.061,u*.139,C(0xbf7c5e),14);
       box(p+Y*.46,line*.142,Y*.568,u*.143,red,14);
       box(p+Y*1.04,line*.159,Y*.04,u*.157,C(0x9f6748),14);
       continue;
     }
     bar(p-Y*.61,p+Y*1.04,.061,c);
     for(float h:{.38f,.97f})bar(p+Y*h,q+Y*h,.052,c);
    }
   }
  }
  if(e.kind==5){
    for(float r=0;r<e.L;r+=3.4){
     P p=rimPoint(r/e.L,-6);
     if(hd(p,marks[11])<55)continue;
     bool recess=hd(p,marks[10]+fortAxis*6.64)<14||hd(p,marks[26])<8.5;
     if(recess)p-=u*10.86;
     if(nearRoad(p).dist<4.64f)continue;
     if(!recess&&(hd(p,marks[9])<265||sinf(.061*p.x+.016*p.z)>.21)){
       // Irregular red sandstone vault. Use shared cross sections at edge boundaries.
       // Noise is evaluated in world coordinates so neither the ceiling nor lip splits at a bend.
       const float xs[]={-4.9,-2.43,-2.54,-2.68,-2.54,-2.28,-1.85,-1.21,-.51,.24,.87,1.64,1.83,1.25,1.04,-.43,-2.2,-4.9};
       const float ys[]={-.84,-.74,.35,1.62,2.25,2.65,2.83,2.99,3.04,3.18,3.03,3.24,3.58,3.88,4.4,4.73,5.08,4.94};
       auto cut=[&](int j,float f){
         P t=rimPoint(f,0);
         float v=t.x*.71f+t.z*.316f;
         float displacement=.087*sinf(v*2.7+j*3.13)+.043*cosf(t.x*1.17+t.z*3.3+j*9.17);
         float wetEdge=smooth((xs[j]+.47)/1.52);
         return rimPoint(f,xs[j]+displacement+wetEdge*(.37*cosf(.24*t.x-.28*t.z)+.16*sinf(v)))+
           Y*(ys[j]+displacement+.13*cosf(v*.44f)+.067*sinf(t.z*1.54));
       };
       float start=r/e.L,last=min(1.f,(r+3.4f)/e.L);
       if(!crossingTrail(rimPoint(start,-2.62),rimPoint(last,-2.62),1.02))for(int g=0;g<4;g++){
         float lo=mix(start,last,g*.25f),hi=mix(start,last,(g+1)*.25f);
         for(int j=0;j<17;j++){
           P h=cut(j,lo),i=cut(j+1,lo),l=cut(j+1,hi),m=cut(j,hi);
           P n=unit(cross3(i-h,m-h));
           if(simd_dot(n,u*(ys[j+1]-ys[j])-Y*(xs[j+1]-xs[j]))<0)n=-n;
           if(j==1||j==2||j==3)walkspace::insert(walkspace::span((h+i)*.5,(m+l)*.5,.06f,abs(h.y-i.y)*.5f));
           quad(h,i,l,m,C(0x9b593e)*(.94+.072*sinf(j*3.7)),14,n);
         }
       }
       if(sinf(p.x*3.12+p.z*.8)>.31){
         P lip=cut(12,start);
         for(int m=0;m<4;m++)spray(lip+u*.06-Y*(m*.145),u*.42-Y,Y,.37,C(0x68792f));
       }
     }
     for(int k=0;k<4;k++){
      float F=k?R(3.6,5.18):3.1;
      P h=p+Y*(k*3.6);if(k==0)h-=u*1.35;
      if(k>=2){
       for(int g=0;g<11;g++){
        P hang=h+u*(F-.25)+d*R(-1.8,1.8)+Y*R(.2,2.8);
        for(int j=0;j<3;j++)spray(hang-Y*(j*.62),dir(R(0,tau))-.64*Y,Y,R(.6,1.5),C(0x759d39)*R(.5,1.1));
       }
      }
      if(nearRoad(h).dist<F+.75)continue;
      tube(h-Y*.8,h+Y*3.8,F,F*.94,C(0xbc6844)*R(.63,.98),9,14,1,.063);
     }
    }
  }
  if(flower||valley){
   P m=a+u*(w+1.12)-Y*.23;
   quad(m,m+d*e.L,m+d*e.L+u*6.3,m+u*6.3,white,12,Y);
   for(float k=0;k<e.L;k+=2.6){
    P rock=m+u*R(1,6)+d*k;float size=R(.38,1.26);
    if(nearRoad(rock).dist>size*1.3+.7)boulder(rock,size);
   }
   if(flower&&!crossingTrail(a+d*e.L*.54+u*1.6,a+d*e.L*.54+u*11,1.49)&&e.a!=indexPOI[16]&&bridgeCount<13&&e.L>18){bridgeCount++;
    P c=a+d*e.L*.54;for(int side:{1,-1}){
     P last=O;
     for(int k=0;k<=24;k++){
      float t=k/24.f;P b=c+u*(1+t*10)+Y*(.08+sin(t*PI)*1.12)+d*side*1.2;
      if(k){P v=(b-last)*.5;box(last+v,d*1.24,Y*.11,unit(v)*.23,stone,14);bar(last+Y*.85,b+Y*.85,.066,fence);}
      if(k%3==0)bar(b,b+Y*.88,.055,fence);last=b;
     }
    }
   }
  }
  if(!vertices.empty())architecture.push_back(freeze(a+d*e.L*.5,e.L*.5+22));
 }
 walkspace::finish();
 fprintf(stderr,"flower bridges %d\n",bridgeCount);
}
