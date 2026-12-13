struct Chunk{Model item;int tick;};
unordered_map<int,Chunk> pool3d;
int frameIndex=0;
vector<Model> batches;
void flushTile(int key,P middle,float radius){
 if(!vertices.empty()){
  auto m=freeze(middle,radius);pool3d[key]={m,frameIndex};batches.push_back(m);
 }else pool3d[key]={Model{},frameIndex};
}
bool reuse(int key){
 auto it=pool3d.find(key);if(it==pool3d.end())return false;
 it->second.tick=frameIndex;
 if(it->second.item.count)batches.push_back(it->second.item);return true;
}
bool clearSite(P p){
 for(const auto &[a,r]:openAreas)if(abs(a.x-p.x)<r&&abs(a.z-p.z)<r&&hd(p,a)<r)return true;
 return false;
}
bool clearTrack(P p,Near n){
 if(n.i>=0){
  Link &e=edges[n.i];if(n.dist<e.width+.32)return true;
  if(e.kind==5&&((simd_dot(p-n.q,lateral(e.d))>=0&&n.dist<32)||n.dist<6.35))return true;
  if(e.kind==4&&n.dist<5)return true;
  if(e.kind==3&&n.dist<6)return true;
 }
 if(coast(p)<1.17||clearSite(p))return true;
 if(hd(p,marks[11])<32&&p.x>marks[11].x)return true;
 float m=simd_dot(p-lower,rail)/railway;
 if(m>-.025&&m<1.028&&abs(simd_dot(p-lower,across))<9)return true;
 return false;
}
void surfaceTile(int x,int z,int step){
 constexpr int S=64;
 int key=10000000+step*100000+x+300*z;if(reuse(key))return;
 int N=S/step;P p={float(x*S),0,float(z*S)};
 struct Node{P p,c;};
 Node row[65],prior[65];
 for(int j=0;j<=N;j++){
  for(int i=0;i<=N;i++){
   P q=p+X*(step*i)+Z*(step*j);Near road=nearRoad(q);
   float edge=road.i<0||edges[road.i].lane==skyway?36:road.dist-edges[road.i].width;
   float kind=road.i<0?0:edges[road.i].lane==redPath?2:edges[road.i].kind;
   q.y=surface(q,road);
   row[i]={q,P{edge,kind,coast(q)}};
   if(j&&i){
    auto tri=[](Node a,Node b,Node c){
     P n=unit(cross3(b.p-a.p,c.p-a.p));if(n.y<0)n=-n;
     vtx(a.p,n,a.c,16);vtx(b.p,n,b.c,16);vtx(c.p,n,c.c,16);
    };
    tri(prior[i-1],row[i-1],row[i]);tri(row[i],prior[i],prior[i-1]);
   }
   if((j==0||j==N)&&i){
    auto a=row[i-1],b=row[i];quad(a.p,b.p,b.p-Y*8,a.p-Y*8,C(0x304528),7,Y);
   }
   if((i==0||i==N)&&j){
    auto a=prior[i],b=row[i];quad(a.p,b.p,b.p-Y*8,a.p-Y*8,C(0x304528),7,Y);
   }
  }
  copy(row,row+N+1,prior);
 }
 for(auto &l:lakes){
  if(p.x>l.r||p.x+S<l.x||p.z>l.b||p.z+S<l.z)continue;
  P a=p+Y*l.h;quad(a,a+Z*S,a+Z*S+X*S,a+X*S,white,8,Y);
 }
 flushTile(key,on(p+X*32+Z*32),55);
}
// Render and collision share stem positions, including the little groups of
// thinner shoots. A collision-only query needs neither an active camera nor Metal.
void thicket(int x,int z,int lod,vector<walkspace::Solid> *solids=nullptr){
 int key=20000000+lod*1000000+z*1024+x;if(!solids&&reuse(key))return;
 P base={float(x*16),0,float(z*16)};
 unsigned int seed=x*36389+z*457417+541;
 for(int k=0;k<73;k++){
  rng.seed(seed+193*k);
  P p=base+X*R(0,16)+Z*R(0,16);Near n=nearRoad(p);
  if(clearTrack(p,n))continue;
  p.y=surface(p,n)-.27;
  auto stem=[&](P root,float height,float r,P lean,int level){
    if(!solids){bamboo(root,height,r,lean,level);return;}
    // Sweep the visible bend from ankle to head height.
    R();R();float curve=R(-.024,.024);
    auto at=[&](float t){return root+Y*(t*height)+lean*(t*t*.83+t*.17)+X*(height*curve*sinf(t*PI));};
    P a=at(.18f/height),b=at(2.07f/height);
    P axis=flat(b-a);
    solids->push_back({(a+b)*.5f,len(axis)<.001f?X:norm(axis),len(axis)*.5f,0,r*1.07f+.012f,1.26f,0,-1});
  };
  bool corridor=n.i>=0&&edges[n.i].kind==2;
  float H=R(10.3,17.4);P lean=dir(R(0,tau))*R(.51,2.77);
  if(n.dist<9&&corridor)lean=norm(n.q-p)*R(2.38,4.72);
  float thick=R(.05,.088);
  // Stable trunk positions, lean and colour across changes of detail.
  if(lod==0&&n.dist<18&&k%6==0){
   float r=R(.13,.5);
   if(solids){
     if(r>.32f)solids->push_back({p+Y*.16f,X,0,0,r*1.2f,r*.71f,0,-2});
   }else{
   boulder(p+Y*.164,r);
   for(int j=0;j<6;j++)spray(p+Y*.26+dir(j)*r,dir(j+.3)+Y*.43,Y,R(.37,1.04),C(0x629337)*R(.64,1.15));
  }
  }
  if(corridor&&n.dist<15&&lod<2&&k%6==2){
    for(int r=0;r<3;r++){
     rng.seed(seed+193*k+73+r*9137);
     P root=p+dir(R(0,tau))*R(.19,.62);
     auto d=nearRoad(root);
     if(d.dist<3.48)continue;
     root.y=surface(root,d)-.12;
     stem(root,H*R(.85,1.17),thick*.71,lean+dir(R(0,tau))*R(.72,1.67),0);
    }
  }
  if(solids){
    rng.seed(seed+193*k+132);stem(p,H,thick,lean,0);
    if(n.dist<9&&k%11==8)solids->push_back({p+Y*.345f+X*.095f,X,.095f,0,.061f,.345f,0,-3});
    continue;
  }
  if(lod==0&&n.dist<13&&k%7==3){
    rng.seed(seed+193*k+336);
    for(int s=0;s<3;s++){
      P q=p+dir(R(0,tau))*R(.26,1.019);Near road=nearRoad(q);
      if(clearTrack(q,road))continue;
      q.y=surface(q,road)-.058f;
      float height=R(.28,1.014),r=R(.041,.093);
      P axis=Y+dir(R(0,tau))*.145;
      for(int m=0;m<7;m++){
        P foot=q+axis*(height*m/7),tip=q+axis*(height*(m+1)/7);
        float w=r*(1-.139*m);
        tube(foot,tip,w,w*.746,C(0x684d30)*(.82+.094*m),7,4);
        P out=dir(m*2.68+s);
        leaf(tip+out*w*.69,tip+out*.071+axis*.077,w*.65,C(0x838037));
      }
    }
  }
  rng.seed(seed+193*k+132);
  if(lod==0||lod==1)bamboo(p,H,thick,lean,lod==0&&n.dist<9?2:lod==0?1:0);
  else if(k%2==0){
   tube(p,p+Y*H+lean,thick*1.12,.018,C(0x648149)*R(.55,.95),4,1);
   P mid=p+Y*H*.64;
   for(int g=0;g<2;g++)spray(mid+Y*g*1.95,dir(R(0,tau))+Y*.21,Y,3.83,C(0x6d943c)*R(.68,1.05));
  }
  if(lod<2&&k%3==0&&n.dist>4.62){
    for(int q=0;q<3;q++){
       P d=dir(R(0,tau));
       P root=p+d*.14+Y*.14;
       spray(root+Y*R(.12,1.4),d*.69+Y*.61,lateral(d)*.51+Y*.43,R(1.,2.47),C(0x5d7e35)*R(.57,1.07));
    }
  }
  if(lod==0&&n.dist<9){
    // Local dry leaf patches. Avoid modifying the seed of the surrounding foliage.
    for(int h=0;h<13;h++){
     P a=p+dir(k*1.013+h*2.381)*(.24+h*.062);auto nr=nearRoad(a);
     if(nr.i>=0&&nr.dist<edges[nr.i].width-.06)continue;
     a.y=surface(a,nr)+.016;
     P b=a+dir(k+h*5.96)*(.12+.053*cos(h));auto end=nearRoad(b);
     b.y=surface(b,end)+.017;
     leaf(a,b,.012,C(0xb19452)*(.73+.24*sin(k+h)));
    }
    if(k%11==8){
      P top=p+Y*.69+X*.191,to=unit(top-p);
      tube(p,top,.061,.057,C(0x86724e),10);
      tube(top,top+to*.003,.057,.044,C(0xd3c596),10);
      tube(top+to*.003,top-to*.046,.044,.043,C(0x3e3820),10);
      tube(top-to*.046,top-to*.048,.043,0,C(0x161b11),10);
    }
  }
  if(lod==0){
   for(int g=0;g<7;g++){
    P a=p+dir(R(0,tau))*R(.12,1.96);auto nr=nearRoad(a);
    if(nr.i>=0&&nr.dist<edges[nr.i].width+.08)continue;
    a.y=surface(a,nr)-.03;float h=R(.22,.71);
    P d=dir(R(0,tau));
    if(g%2==0)spray(a,d*.9+Y*.67,Y*.61+lateral(d)*.31,h*1.81,C(0x7d973b)*R(.65,1.15));
    else for(int j=0;j<9;j++){P v=dir(R(0,tau));leaf(a,a+(v*R(.31,1.27)+Y*R(.33,1.21))*h,R(.008,.025),C(0x7d973b)*R(.54,1.26));}
   }
   if(n.dist<6||k%8==0)for(int r=0;r<3;r++){
    P d=dir(R(0,tau)),w=lateral(d);float l=R(.23,.89);
    auto at=[&](float v){return p+Y*.27+l*(d*v+Y*(1.49*v-1.08*v*v));};
    for(int j=0;j<10;j++)for(int s:{1,-1}){float t=j*.1;leaf(at(t),at(t+.1)+w*s*((1-t)*.18*l)+Y*.037,.016*l,C(0x8db43b)*R(.64,1.16));}
   }
  }
 }
 if(solids)return;
 if(lod==0){
  rng.seed(seed+87336);
  for(int k=0;k<990;k++){
   P p=base+X*R(0,16)+Z*R(0,16);Near n=nearRoad(p);
   if(n.i<0||abs(n.dist-edges[n.i].width)>1.24)continue;
   p.y=surface(p,n)+.021;
   leaf(p,p+dir(R(0,tau))*R(.069,.188),R(.008,.028),C(R()<.5?0xc57928:0xd9a14d)*R(.54,1.),0);
  }
 }
 flushTile(key,on(base+X*8+Z*8)+Y*7,23);
}
void treetops(int x,int z,int lod){
 int key=30000000+lod*100000+z*300+x;if(reuse(key))return;
 P start={float(x*64),0,float(z*64)};
 rng.seed(x*1398+z*6831);
 int n=lod==0?454:lod==1?248:lod==2?115:44;
 for(int k=0;k<n;k++){
  // independent stems with nested levels, compact pointed crowns
  P p=start+X*R(0,64)+Z*R(0,64);
  float size=R(2.42,3.83)*(k<44?1.52f:k<115?1.25f:1.f);
  float phase=R(0,tau),light=R(.80,1.075),tip=R(-1.22,1.46);
  Near r=nearRoad(p);if(clearTrack(p,r))continue;
  p.y=surface(p,r);
  float grove=.5+.24*sinf(p.x*.035+p.z*.092)+.26*cosf(p.x*.074-p.z*.061);
  float h=11.64+tip*1.35+3.09*(grove-.5)+cosf(p.x*.19+p.z*.26)*.82;
  P col=(C(0x39683a)*(1-grove)+C(0x739442)*grove)*light;
  P q=p+Y*h;
  if(k<138&&r.dist>4.7&&lod<2){
    float bush=2.06+.54*tip;
    P side=dir(phase)*bush*1.6,up=Y*bush*1.34;
    P mid=p+Y*1.28;
    quad(mid-side+up,mid+side+up,mid+side-up,mid-side-up,col*.79,6,Y);
  }
  int L=k<115?3:2;
  for(int j=0;j<L;j++){
    float a=phase+1.77*j;
    float spread=.72+.31f*cosf(phase*3+j*2.7);
    P side=dir(a)*size,up=Y*size*spread+dir(a+1.57)*size*(j==2?.91:.31);
    P tipCenter=q+dir(a+.75)*size*.29+Y*(size*.215*sin(phase*3+j));
    quad(tipCenter-side+up,tipCenter+side+up,tipCenter+side-up,tipCenter-side-up,col*(.89+.19*spread),6,Y);
  }
  if(k<143&&r.dist>5.5){
    P side=dir(phase)*size*1.52,up=Y*size*1.24;
    P base=p+Y*6.51;
    quad(base-side+up,base+side+up,base+side-up,base-side-up,col*.59,6,Y);
  }
 }
 flushTile(key,on(start+X*32+Z*32)+Y*7,67);
}
vector<Model> ridges;
void distantHills(){
 // Match the native surface at the park boundary, extend the skyline with Skadi.
 static float outer[663][751];
 FILE *fp=fopen("assets/mountains.bin","rb");
 if(!fp||fread(outer,1,sizeof(outer),fp)!=sizeof(outer))exit(3);
 fclose(fp);
 auto at=[](int i,int j){
   float x=i*64-16000,z=j*64-16000;
   float margin=min(min(x,z),min(15890-x,10390-z));
   float h=mix(outer[j][i],val(relief,x,z),smooth((margin+90)/220));
   // Small crown-height variation in the outer forest only, leaving roads and terrain elevations intact.
   float canopy=(1.f-smooth((margin+480)/480))*(2.45f*sinf(i*2.137f+j*1.293f)+1.55f*cosf(i*1.77f-j*2.196f));
   return P{x,h-18.5f+canopy,z};
 };
 auto node=[&](int i,int j){
   P dx=at(min(750,i+1),j)-at(max(0,i-1),j);
   P dz=at(i,min(662,j+1))-at(i,max(0,j-1));
   return Vertex{at(i,j),unit(cross3(dz,dx)),F{1,1,1,11}};
 };
 // The same mesh and normals in blocks. Extract a conservative bound from
 // actual geometry instead of submitting all 1.45M skyline vertices per pass.
 vector<int> xs,zs;
 for(int i=0;i<=750;i+=(i<210||i>=540)?2:1)xs.push_back(i);
 for(int j=0;j<=662;j+=(j<212||j>=450)?2:1)zs.push_back(j);
 constexpr int span=44;
 for(int z=0;z+1<zs.size();z+=span)for(int x=0;x+1<xs.size();x+=span){
   P lo=P{1e6,1e6,1e6},hi=-lo;
   vector<Vertex> row,prev;
   for(int j=z;j<=z+span&&j<zs.size();j++){
     row.clear();
     for(int i=x;i<=x+span&&i<xs.size();i++){
       int k=row.size();row.push_back(node(xs[i],zs[j]));
       lo=simd_min(lo,row.back().p);hi=simd_max(hi,row.back().p);
       if(j!=z&&k)vertices.insert(vertices.end(),{prev[k-1],row[k-1],row[k],row[k],prev[k],prev[k-1]});
     }
     prev.swap(row);
   }
   auto block=freeze((hi+lo)*.5,simd_length(hi-lo)*.5f+2.f);
   block.background=true;ridges.push_back(block);
 }
}
void surroundings(Shot s){
 frameIndex++;batches.clear();
 P eye=s.eye,f=unit(s.target-eye);float alt=max(0.f,eye.y-elev(eye));
 float vCos=cosf(atanf(tanf(s.fov*PI/360)*sqrtf(1+float(W)*W/(H*H))));
 auto visible=[&](P mid,float radius){
  P v=mid-eye;
  if(s.mode==4&&s.hideBody&&simd_dot(v,-facing(-s.yaw))+radius*1.45>.73f*simd_length(v))return true;
  return simd_dot(v,f)+radius*1.45>vCos*simd_length(v);
 };
 for(auto &m:ridges)if(visible(m.center,m.size))batches.push_back(m);
 for(auto &m:architecture)if(m.count&&hd(m.center,eye)<max(1620.f,alt*1.4f)&&visible(m.center,m.size))batches.push_back(m);
 int xx=int(eye.x/64),zz=int(eye.z/64);
 int r=alt<215?12:18;
 for(int z=zz-r;z<=zz+r;z++)for(int x=xx-r;x<=xx+r;x++){
  if(z<0||x<0||x>=248||z>=162)continue;
  P m={float(x*64+32),0,float(z*64+32)};m.y=val(relief,m.x,m.z);
  float d=hd(m,eye);if(d>r*64||!visible(m,83)&&d>97)continue;
  float D=max(d,alt*.76f);
  surfaceTile(x,z,D<108?1:D<260?4:D<475?8:16);
  if(D<991)treetops(x,z,D<142?0:D<302?1:D<580?2:3);
 }
 xx=int(eye.x/16);zz=int(eye.z/16);
 if(alt<66)for(int z=zz-6;z<=zz+6;z++)for(int x=xx-6;x<=xx+6;x++){
  P m={float(x*16+8),0,float(z*16+8)};m.y=val(relief,m.x,m.z)+7;
  float d=hd(m,eye);if(d>85||(!visible(m,23)&&d>36))continue;
  thicket(x,z,d<25?0:d<53?1:2);
 }
 if(pool3d.size()>1100||frameIndex%12==0){
  for(auto it=pool3d.begin();it!=pool3d.end();){
   if(it->second.tick<frameIndex-3)it=pool3d.erase(it);else ++it;
  }
 }
}
