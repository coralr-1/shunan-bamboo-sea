float relief[1040][1590],wet[1040][1590];
struct Lake{float x,z,r,b,h;};
vector<Lake> lakes;
float val(float m[][1590],float x,float z){
 float a=clamp(x*.1f,0.f,1588.99f),b=clamp(z*.1f,0.f,1038.99f);int i=a,j=b;
 return mix(mix(m[j][i],m[j][i+1],a-i),mix(m[j+1][i],m[j+1][i+1],a-i),b-j);
}
float coast(P p){return val(wet,p.x,p.z);}
float waterY(P p,float margin=0){
 for(auto &a:lakes)if(p.x>a.x-margin&&p.x<a.r+margin&&p.z>a.z-margin&&p.z<a.b+margin)return a.h;
 return -10000;
}
float len(P a){return sqrtf(a.x*a.x+a.z*a.z);}
float hd(P a,P b){return len(a-b);}
P flat(P a){a.y=0;return a;}
P norm(P a){return flat(a)/max(.0001f,len(a));}
V2 metric[12];
float mapDistance(P a,P b){
 float u=clamp((a.z+b.z)*.0005f,0.f,10.99f);int i=int(u);
 V2 k=metric[i]+(metric[i+1]-metric[i])*(u-i);
 return hypotf(k.x*(a.x-b.x),k.y*(a.z-b.z));
}
float angle(P f){return atan2f(f.x,-f.z);}
P facing(float a){return {sinf(a),0,-cosf(a)};}
P lateral(P a){return {-a.z,0,a.x};}
float orient(float a,float b,float w){return a+remainderf(b-a,tau)*sat(w);}
struct Link {int a,b,kind,lane;float width,L;P d;bool estimate;};
struct Trail {vector<int> nodes;int kind;};
vector<Trail> ways;vector<Link> edges;vector<P> pts,marks;
vector<vector<int>> inc;
vector<int>grid[180][260],indexPOI;
NSArray *sites,*waynames;
NSString *title(int i){if(i==29)return @"停车处";return sites[i][0];}
float widthFor(int kind){return kind==1?3.16:kind==2?3.25:kind==4?1.47:1.75;}
struct Near {int i=-1;float dist=50,t=0;P q=O;};
Near nearRoad(P p,bool all=false){
 Near res;float squared=all?1e20:45*45;
 auto one=[&](int i){
  const Link &e=edges[i];P a=pts[e.a],r=p-a;
  float t=clamp(r.x*e.d.x+r.z*e.d.z,0.f,e.L);
  P d=r-e.d*t;float ds=d.x*d.x+d.z*d.z;
  if(ds<squared){squared=ds;res.i=i;res.q=a+e.d*t;res.t=t;}
 };
 if(all){for(int i=0;i<edges.size();i++)one(i);}
 else for(int i:grid[clamp(int(p.z/64),0,179)][clamp(int(p.x/64),0,259)])one(i);
 res.dist=sqrtf(squared);return res;
}
float native(P p){
 float h=val(relief,p.x,p.z);float d=coast(p);
 if(d<48){
  float w=waterY(p,50);
  if(w>0)h=mix(w+max(-5.f,d*.23f),h,smooth((d-6)/42));
 }
 return h;
}
int closestMark(P p,float *dist=nullptr){
 float best=1e8;int id=0;
 for(int k=0;k<marks.size();k++){float d=hd(marks[k],p);if(d<best){best=d;id=k;}}
 if(dist)*dist=best;return id;
}
vector<int>stream;
int redPath=-1,skyway=-1;P towerBase;
bool deck(Near n){return n.i>=0&&edges[n.i].lane==skyway&&n.dist<edges[n.i].width+.18;}

P templeAxis=O,fortAxis=-Z;
P fortLocal(P pos){
 P v=pos-marks[10];
 return {simd_dot(v,lateral(fortAxis)),v.y,-simd_dot(v,fortAxis)};
}
P fromFort(P v){return lateral(fortAxis)*v.x+Y*v.y-fortAxis*v.z;}
float stairAtTemple(P p,float terrain,bool actual){
 if(marks.size()<=13||hd(p,marks[13])>54)return terrain;
 P v=p-marks[13];
 float t=simd_dot(v,templeAxis),side=simd_dot(v,lateral(templeAxis))-1.52;
 float court=smooth((t-11.35f)/6.f);
 float influence=smooth((10.f+13.f*court-abs(side))/(1.51f+5.25f*court))*smooth((t+3)/4.3)*smooth((43.f-t)/11.f);
 if(influence<=0)return terrain;
 float k=clamp((t-1.55f)/.36f,0.f,32.f);
 float tread=marks[13].y+min(32.f,floorf(k)+1)*.1494f;
 if(actual&&t>=1.55&&t<=17.478&&abs(side)<8.47)return tread;
 if(actual)return terrain;
 return mix(terrain,marks[13].y-.074f+k*.1494f,influence);
}
struct FallSite{
 P base=O,right=O,inward=O;float size=0;
 P local(P p)const{
   P a=p-base;return P{simd_dot(a,right),a.y,simd_dot(a,inward)}/size;
 }
 float bowl(P p)const{
   if(!size||hd(p,base)>size*20)return 0;
   P v=local(p);
   float d=hypotf(v.x*.105f,(v.z+4.4f)*.146f)+.041f*sinf(v.x*1.82+v.z*.97)+.037*cosf(v.z*2.7-v.x*.22);
   return smooth((1.1f-d)/.4f);
 }
};
FallSite cataracts[2];
float surface(P p,Near n){
 float h=native(p);
 if(n.i>=0&&edges[n.i].lane!=skyway){
  auto &e=edges[n.i];float spread=max(7.6f,min(39.f,abs(n.q.y-h)*2.1f));
  float v=smooth((n.dist-e.width-.18)/spread);
  if(abs(p.x-7480)<66&&abs(p.z-4180)<86){
    v*=smooth((n.dist-12.f)/15.f);
  }
  h=mix(n.q.y,h,v);
  if(stream[n.i]&&simd_dot(p-n.q,lateral(e.d))>0){
    float d=n.dist-e.width;
    h=mix(h,n.q.y-1.42f,smooth((d-.1f)/1.8f)*smooth((8.8f-d)/1.9f));
  }
 }
 if(marks.size()>11&&hd(p,marks[11])<48){
    P v=p-marks[11];
    float q=smooth((v.x-.15f)/10.7f)*smooth((47.-hd(p,marks[11]))/15.);
    h=mix(h,min(h,waterY(marks[11],38)+.086f),q);
 }
 if(marks.size()>10){
  P v=fortLocal(p);
  float apr=smooth((7.5-abs(v.x))/4.3)*smooth((v.z+11.)/3.5)*smooth((.69-v.z)/1.52);
  h=mix(h,marks[10].y-.055f,apr);
 }
 if(towerBase.y>0&&hd(p,towerBase)<17){
  h=mix(towerBase.y-.09f,h,smooth((hd(p,towerBase)-9.25f)/6.7f));
 }
 if(!marks.empty()&&hd(p,marks[0])<43.f){
   P forward=norm(pts[1]-marks[0]),delta=p-marks[0];
   float x=abs(simd_dot(delta,lateral(forward))),z=simd_dot(delta,forward);
   float weight=smooth((25.f-x)/7)*smooth((z+35)/10)*smooth((19-z)/9);
   h=mix(h,marks[0].y,weight);
 }
 for(auto &site:cataracts){
   float wet=site.bowl(p);
   if(wet>0){
     float grade=n.i<0?1:smooth((n.dist-edges[n.i].width-.2f)/2.3f);
     h=mix(h,site.base.y+(1.6f-wet*3.f)*site.size,grade*min(1.f,wet*3.f));
   }
 }
 return stairAtTemple(p,h,false);
}
bool onRing(P p){
 if(marks.size()<9)return false;
 P v=p-marks[8];float d=len(v-Z*9.38);
 return (d<5.29&&d>2.66)||(v.z>-.04&&v.z<5.2&&abs(v.x)<1.49);
}
P lookoutDir={-.92308,0,-.384615};
float lookoutRise(float v){return min(5.15f,max(0.f,v-1.6f)*.194f);}
bool onLookout(P p){
 if(marks.size()<16)return false;
 P v=p-marks[15];float d=simd_dot(v,lookoutDir);
 return d>=1.55&&d<39.91&&abs(simd_dot(v,lateral(lookoutDir)))<1.38;
}
// Treads of the two entrance stairs follow the visible stone blocks.
bool entranceBlocked(P q){
 if(!marks.empty()&&hd(q,marks[0])<27){
   P f=norm(pts[1]-marks[0]),v=q-marks[0];
   float x=abs(simd_dot(v,lateral(f))),z=simd_dot(v,f);
   if((abs(x-4.06f)<.58f||abs(x-9.43f)<.58f)&&abs(abs(z)-3.28f)<.6f)return true;
   if(abs(x-13.39f)<3.46f&&abs(z-.31f)<4.03f)return true;
   if(abs(x-5.276f)<1.02f&&abs(z-.71f)<1.8f)return true;
   if(abs(x-5.596f)<.65f&&z< -7.35f&&z> -17.78f)return true;
 }
 if(marks.size()>13&&hd(q,marks[13])<18){
   P v=q-marks[13];float x=abs(simd_dot(v,lateral(templeAxis))-1.52f),z=simd_dot(v,templeAxis);
   if(z>1.57&&z<13.34&&x<1.064)return true;
   if(z>14.1&&z<15.72&&((x>2.66&&x<4.44)||(x>7.12&&x<8.23)))return true;
 }
 P v=q-towerBase;
 if(hd(q,towerBase)<5.22){
  if(v.x>1.3&&abs(v.z)<.72)return false;
  float span=max(abs(v.x),max(abs(v.x*.5f+.8660254f*v.z),abs(v.x*.5f-.8660254f*v.z)));
  if(span<3.12)return true;
 }
 P a=fortLocal(q);
 if(a.z< -4.58&&a.z> -10.38&&abs(a.x)<(a.z< -7.76?1.38:6.65))
  return (abs(a.x)>.813||a.z< -9.83);
 return false;
}
float elev(P p){
 if(marks.size()>10){
  P v=p-towerBase;
  if(abs(v.z)<1.86&&v.x>=.5&&v.x<6.91){
    return towerBase.y+.14f+clamp(floorf((6.898f-v.x)/.316f),0.f,7.f)*.166f;
  }
  P q=fortLocal(p);
  if(abs(q.x)<(q.z< -7.1?1.32:1.85)&&q.z< -2.57&&q.z> -10.28){
    return marks[10].y+min(1.36f,.122f+floorf((-q.z-2.565f)/.284f)*.17f);
  }
 }
 if(onLookout(p))return marks[15].y+lookoutRise(simd_dot(p-marks[15],lookoutDir));
 if(onRing(p))return marks[8].y;
 if(marks.size()>4&&hd(marks[4],p)<21){
   P v=p-marks[4];
   if(v.z>=6&&abs(hypotf(v.x/8,(v.z-6)/9)-1)<.167)return marks[4].y+1.2f*sat((v.z-6)/9);
   if(v.z>=0&&v.z<=6&&abs(abs(v.x)-v.z*1.333f)<1.6f)return marks[4].y;
 }
 auto n=nearRoad(p);return deck(n)?n.q.y:stairAtTemple(p,surface(p,n),true);
}
P on(P p){p.y=elev(p);return p;}
P midEdge(int i,float t){return pts[edges[i].a]+edges[i].d*t;}
auto jsonFile(NSString *file){return [NSJSONSerialization JSONObjectWithData:[NSData dataWithContentsOfFile:[@"assets/" stringByAppendingString:file]] options:0 error:nil];}
P lower,upper,rail,across;float railway;
float tops[13];float postT[]={0,.068,.134,.24,.31,.392,.464,.543,.65,.768,.814,.92,1};
#include "cabin.h"
P rope(float t,int side=1){
 t=sat(t);int i=0;while(i<11&&t>postT[i+1])i++;
 float v=(t-postT[i])/(postT[i+1]-postT[i]);
 return flat(lower)+rail*(t*railway)+across*float(side*3.48)+Y*(mix(tops[i],tops[i+1],v)-v*(1-v)*(postT[i+1]-postT[i])*144);
}
P car(float t){return rope(t)-Y*3.86;}
void initializeMap(){
 for(int i:{0,1}){
  FILE *f=fopen(i?"assets/lakes.bin":"assets/terrain.bin","rb");if(!f||fread(i?wet:relief,1,sizeof(relief),f)!=sizeof(relief))exit(2);fclose(f);
 }
 for(NSArray *a in jsonFile(@"levels.json"))lakes.push_back({[a[0] floatValue],[a[1] floatValue],[a[2] floatValue],[a[3] floatValue],[a[4] floatValue]});
 NSDictionary *data=jsonFile(@"paths.json");sites=data[@"sites"];waynames=data[@"streets"];
 for(int i=0;i<12;i++){
  NSArray *m=data[@"scale"][i];metric[i]=V2{[m[0] floatValue],[m[1] floatValue]};
 }
 for(NSArray *v in data[@"pts"]){
  P p={[v[0] floatValue],0,[v[1] floatValue]};
  p.y=max(native(p),coast(p)<22?waterY(p)+.94f:-10000.f);pts.push_back(p);
 }
 inc.resize(pts.size());
 for(NSArray *row in waynames){
  if([row[0] isEqualToString:@"竹尖漫步"])skyway=ways.size();
  if([row[0] isEqualToString:@"望龙坪步道"])redPath=ways.size();
  Trail w;w.kind=[row[2]intValue];
  for(NSNumber *x in row[1]){
   int j=x.intValue;
   if(!w.nodes.empty()){
    int k=w.nodes.back();P a=pts[k],b=pts[j];float L=hd(a,b);int index=edges.size();
    if(L<.01)continue;
    edges.push_back({k,j,w.kind,(int)ways.size(),widthFor(w.kind),L,(b-a)/L,[row[3]intValue]==0});
    stream.emplace_back([row[0] isEqualToString:@"花溪谷"]||[row[0] isEqualToString:@"忘忧谷溯溪"]);
    inc[k].push_back(index);inc[j].push_back(index);
    for(int z=int((min(a.z,b.z)-50)/64);z<=int((max(a.z,b.z)+50)/64);z++)
    for(int x=int((min(a.x,b.x)-50)/64);x<=int((max(a.x,b.x)+50)/64);x++)grid[z][x].push_back(index);
   }
   w.nodes.push_back(j);
  }
  ways.push_back(w);
 }
 // Continuous vertical grade at network nodes; the same function drives terrain and feet.
 for(int pass=0;pass<1800;pass++){
  float residual=0;
  for(auto &e:edges){
  float a=pts[e.a].y,b=pts[e.b].y;
  float diff=b-a,m=e.L*(e.kind==1?.175:e.kind==5?.161:.295);
  if(abs(diff)>m){
    float d=(diff-clamp(diff,-m,m))*.5;
    residual=max(residual,abs(d));
    pts[e.a].y+=d;pts[e.b].y-=d;
  }
 }
  for(auto &p:pts)if(coast(p)<16)p.y=max(p.y,waterY(p)+.96f);
  if(residual<.0002f)break;
 }
 if(skyway>=0){
  auto &w=ways[skyway].nodes;
  for(int j=1;j+1<w.size();j++){
    float q=min(j,int(w.size()-j-1))*5.04f;
    pts[w[j]].y+=smooth(q/98.f)*11.8f;
  }
  for(int i=0;i<12;i++)for(int j=1;j+1<w.size();j++){
    auto &p=pts[w[j]];p.y=max(native(p)+.1f,(pts[w[j-1]].y+p.y*2+pts[w[j+1]].y)*.25f);
  }
 }
 // Carry the temple landing back into the approach. Otherwise the newly lifted
 // terrace cuts straight across the descending centreline at its far edge.
 {
   int gate=[sites[13][1] intValue];
   auto &w=ways[edges[inc[gate][0]].lane].nodes;
   int at=int(find(w.begin(),w.end(),gate)-w.begin());
   float level=pts[gate].y+4.7808f;
   for(int i=at-1;i>=0;i--){
      P &p=pts[w[i]];P prev=pts[w[i+1]];
      float length=hd(p,prev),rise=.23f*length;
      if(hd(p,pts[gate])<42)p.y=level;
      else p.y=clamp(p.y,prev.y-rise,prev.y+rise);
   }
 }
 for(auto &e:edges)e.d=(pts[e.b]-pts[e.a])/e.L;
 for(NSArray *a in sites){int k=[a[1]intValue];marks.push_back(pts[k]);indexPOI.push_back(k);}
 // Orient the fort into the escarpment, normal to the two neighbouring trail tangents.
 int gate10=indexPOI[10];P tangent=O;
 for(auto n:inc[gate10])if(edges[n].kind==5)tangent+=norm(edges[n].d);
 fortAxis=len(tangent)>.1f?-lateral(norm(tangent)):-Z;
 auto &approach=edges[inc[indexPOI[13]][0]];templeAxis=norm(approach.d)*(approach.a==indexPOI[13]?1:-1);
 towerBase=marks[6]-X*12;lower=marks[5];upper=marks[22];rail=norm(upper-lower);across=lateral(rail);railway=hd(upper,lower);
 for(int i=0;i<13;i++)tops[i]=native(lower+rail*(postT[i]*railway))+(i==0||i==12?4.05f:32.f);
 tops[0]=lower.y+4.05;tops[12]=upper.y+4.05;
 for(int i=0;i<12;i++)for(int k=0;k<=40;k++){
  float t=mix(postT[i],postT[i+1],k*.025f);P p=rope(t);
  float limit=elev(p)+min(16.f,3.8f+min(t,1-t)*420.f)-p.y;
  if(limit>0){if(i>0)tops[i]+=limit;if(i<11)tops[i+1]+=limit;}
 }
 fprintf(stderr,"Map %zu points, %zu links, %zu sites. Cable %.1f m\n",pts.size(),edges.size(),marks.size(),railway);
}
void bypassParkedCar(vector<P> &path);
struct Route{
 vector<P> trail;float walkLeft=0;bool motorRoute=false;
 void motor(P p,int k);
 vector<P> path;float left=0,est=0;int goal=-1;int ptr=1;
 void cancel(){goal=-1;motorRoute=false;walkLeft=0;trail.clear();path.clear();left=est=0;ptr=1;}
 void set(P p,int k,P parked=O){
  cancel();goal=k;
  // Walk back to the neck of a side platform before joining the road.
  P join=onLookout(p)?marks[15]:onRing(p)?marks[8]:p;
  auto n=nearRoad(join,true);auto &e=edges[n.i];int dest=k==29?0:indexPOI[k];
  vector<float> d(pts.size(),1e10);vector<int> next(pts.size(),-1);
  priority_queue<pair<float,int>> pq;
  Near carRoad;
  if(k==29){
   carRoad=nearRoad(parked,true);auto &carEdge=edges[carRoad.i];
   for(int id:{carEdge.a,carEdge.b}){d[id]=mapDistance(pts[id],carRoad.q);pq.push({-d[id],id});}
  }else{pq.push({0,dest});d[dest]=0;}
  while(!pq.empty()){
   auto [cost,i]=pq.top();pq.pop();if(-cost>d[i])continue;
   for(int j:inc[i]){auto &a=edges[j];int v=a.a==i?a.b:a.a;float dd=d[i]+mapDistance(pts[a.a],pts[a.b]);
    if(d[v]>dd){next[v]=i;d[v]=dd;pq.push({-dd,v});}}
  }
  path.push_back(p);ptr=1;
  if(onRing(p)){
   P center=marks[8]+Z*9.38;
   float radius=hd(center,p);
   if(radius<5.29&&radius>2.66){
    float angle=atan2f(p.z-center.z,p.x-center.x);
    float arc=remainderf(-PI*.5f-angle,tau);
    for(int j=0;j<=16;j++)path.push_back(center+dir(angle+arc*j/16)*4);
   }
  }
  if(hd(path.back(),n.q)>.05)path.push_back(n.q);
  int x=mapDistance(n.q,pts[e.a])+d[e.a]<mapDistance(n.q,pts[e.b])+d[e.b]?e.a:e.b;
  if(k==29&&carRoad.i==n.i)x=-1;
  while(x!=-1){if(hd(path.back(),pts[x])>.01)path.push_back(pts[x]);x=next[x];}
  if(k==29)path.push_back(parked);
  bypassParkedCar(path);
  update(p);
 }
 void update(P p){
  while(ptr<path.size()&&hd(p,path[ptr])<.3)ptr++;
  left=est=0;if(ptr>=path.size())return;
  for(int i=ptr;i<path.size();i++){
    P a=i==ptr?p:path[i-1],b=path[i];float l=mapDistance(a,b);
    auto n=nearRoad((a+b)*.5);if(n.i<0||edges[n.i].estimate||n.dist>3.5)est+=l;
    left+=l;
  }
 }
 P look(P p,float m){
  for(int i=ptr;i<path.size();i++){float d=hd(p,path[i]);if(m<d)return p+norm(path[i]-p)*m;m-=d;p=path[i];}
  return p;
 }
};
