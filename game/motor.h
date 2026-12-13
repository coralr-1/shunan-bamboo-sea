// Cars use public/modelled carriageways only. A map goal can include an onward walk.
P gateIn(){return norm(marks[0]-pts[ways[21].nodes.back()]);}
Near asphaltNear(P p,bool all=false){
 Near result;float best=all?1e20f:45.f*45.f;
 auto test=[&](int i){
   auto &e=edges[i];if(e.kind!=1)return;
   P a=pts[e.a];float t=clamp(simd_dot(flat(p-a),e.d),0.f,e.L);
   P q=a+e.d*t,v=flat(q-p);float z=simd_length_squared(v);
   if(z<best){best=z;result.i=i;result.t=t;result.q=q;}
 };
 if(all)for(int j=0;j<edges.size();j++)test(j);
 else for(int j:grid[clamp(int(p.z/64),0,179)][clamp(int(p.x/64),0,259)])test(j);
 result.dist=sqrtf(best);return result;
}
void Route::motor(P p,int k){
 cancel();if(k<0||k>=marks.size())return;
 auto road=asphaltNear(p,true);if(road.i<0)return;
 auto &e=edges[road.i];int dest=indexPOI[k],stop=-1;
 // Find accessible car park / trail junction with shortest remaining walk.
 using Item=pair<float,int>;priority_queue<Item> heap;
 vector<float> w(pts.size(),1.e9),d(pts.size(),1.e9);
 vector<int> walk(pts.size(),-1),next(pts.size(),-1);
 w[dest]=0;heap.push({0,dest});
 auto propagate=[&](bool carOnly,vector<float> &cost,vector<int> &toward){
   while(!heap.empty()){
     auto [c,i]=heap.top();heap.pop();if(-c>cost[i])continue;
     for(int j:inc[i]){
       auto &r=edges[j];if(carOnly&&r.kind!=1)continue;
       int v=r.a==i?r.b:r.a;float z=cost[i]+mapDistance(pts[i],pts[v]);
       if(z<cost[v]){cost[v]=z;toward[v]=i;heap.push({-z,v});}
     }
   }
 };
 propagate(false,w,walk);
 for(int i:{e.a,e.b}){d[i]=mapDistance(road.q,pts[i]);heap.push({-d[i],i});}
 propagate(true,d,next);
 for(int i=0;i<pts.size();i++)if(d[i]<1.e8&&(stop<0||w[i]<w[stop]-.05f||(abs(w[i]-w[stop])<.05f&&d[i]<d[stop])))stop=i;
 if(stop<0)return;
 goal=k;motorRoute=true;walkLeft=w[stop];path.push_back(p);
 for(int i=stop;i!=-1;i=next[i])path.push_back(pts[i]);
 reverse(path.begin()+1,path.end());
 // Join smoothly from the current lane. Do not start with a sideways turn onto the centre line.
 if(path.size()>2&&hd(p,path[1])<2.f)path.erase(path.begin()+1);
 for(int i=stop;i!=-1;i=walk[i])trail.push_back(pts[i]);
 update(p);
}
bool clearExit(P q);
struct Motor{
 P at=O;float yaw=0,vel=0,steer=0,roll=0,trip=0,tilt=0,lean=0;
 bool braking=false,active=false;
 // A slow three-point manoeuvre, with continuous position, heading and wheel roll.
 float turnT=-1,turnYaw=0,turnDir=1,turnSide=1;
 P turnBase=O;
 bool turning()const{return turnT>=0;}
 P arc(float a)const{
   float x=sinf(a),z=1-cosf(a);
   if(a>PI/3){x=1.7320508f-x;z=1-z;}
   if(a>2*PI/3){x=sinf(a);z=-1-cosf(a);}
   return turnBase+(facing(turnYaw)*x+lateral(facing(turnYaw))*(z*turnSide))*turnDir*2.52f;
 }
 bool beginTurn(){
   if(turning()||abs(vel)>.15f)return false;
   turnBase=at;turnYaw=yaw;
   // The west forecourt has a wider paved apron than a normal mountain road.
   float best=hd(at,marks[0])<21.f?3.025f:2.305f,chosen=0,side=1;
   for(int sign:{-1,1})for(int handed:{1,-1}){
     turnDir=sign;turnSide=handed;
     float worst=0;
     for(int k=0;k<=48;++k){
       P q=arc(PI*k/48);worst=max(worst,asphaltNear(q).dist);
       if(entranceBlocked(q)||!dry(q))worst=10;
     }
     if(worst<best){best=worst;chosen=sign;side=handed;}
   }
   if(!chosen)return false;
   turnT=0;turnDir=chosen;turnSide=side;return true;
 }
 void reset(){
   *this=Motor{};P f=gateIn();at=on(marks[0]-f*12.6+lateral(f)*1.47);yaw=angle(f);
 }
 P door(int side=-1)const{
   P f=facing(yaw);return on(at+lateral(f)*side*1.41+f*.23);
 }
 P exitPoint()const{
   for(float dz:{0.f,-.87f,1.12f,-1.86f})for(int side:{-1,1}){
     P q=on(door(side)+facing(yaw)*dz);
     if(asphaltNear(q).dist<3.23&&clearExit(q))return q;
   }
   for(float dz:{-2.78f,2.78f})for(float dx:{0.f,-1.f,1.f}){
     P q=on(at+facing(yaw)*dz+lateral(facing(yaw))*dx);if(clearExit(q))return q;
   }
   return at;
 }
 bool inside(P p)const{
   P f=facing(yaw),v=flat(p-at);
   return abs(simd_dot(v,f))<2.59&&abs(simd_dot(v,lateral(f)))<1.34;
 }
 void tick(float dt,float gas,float wheel,bool brake,bool quick,bool &cruise,Route &r){
   float oldVel=vel;
   if(gas||wheel||brake)cruise=false;
   float top=quick?20.5f:13.9f;
   braking=brake||gas*vel<-.12f;
   if(turning()&&(gas||wheel||brake))turnT=-1;
   if(turning()){
     turnT+=dt/1.82f;
     int leg=min(2,(int)turnT);
     float phase=clamp(turnT-leg,0.f,1.f);
     float a=PI/3*(leg+smooth(phase));
     P q=arc(a);float direction=turnDir*(leg==1?-1:1);
     vel=direction*hd(q,at)/dt;at=q;yaw=turnYaw+turnSide*a;
     steer=mix(steer,.68f*direction*turnSide,min(1.f,dt*10.f));
     braking=phase>.66f;
     if(turnT>=3){turnT=-1;vel=steer=0;at=turnBase;}
   }else if(cruise){
     float remaining=r.left;
     P preview=r.look(at,clamp(vel*.58f+3.1f,3.8f,12.f));
     float error=remainderf(angle(preview-at)-yaw,tau);
     float upcoming=abs(remainderf(angle(r.look(at,clamp(vel*1.72f+10,11.f,38.f))-at)-yaw,tau));
     float limit=min(top,min(4.5f/(.14f+upcoming),sqrtf(2*5.7f*remaining)));
     vel+=clamp(limit-vel,-8.4f*dt,3.6f*dt);
     braking=limit<oldVel-.2f;
     steer=mix(steer,clamp(error*1.7f,-.58f,.58f),1-expf(-dt*8));
     float step=max(0.f,vel)*dt;
     while(step>0&&r.ptr<r.path.size()){
       P target=r.path[r.ptr];float dist=hd(at,target);
       if(dist>step){at+=norm(target-at)*step;step=0;}
       else{at=target;step-=dist;r.ptr++;}
     }
     yaw=orient(yaw,angle(preview-at),1-expf(-dt*8.f));
     r.update(at);
     if(r.ptr>=r.path.size()||r.left<.34f){vel=0;cruise=false;braking=true;}
   }else{
     float target=brake?0.f:gas<0?-5.f:gas*top;
     float acc=brake?13.5f:braking?9.8f:gas?(gas<0?3.1f:4.6f):1.47f+abs(vel)*.061f;
     vel+=clamp(target-vel,-acc*dt,acc*dt);
     steer=mix(steer,wheel*(.61f/(1+.0128f*vel*vel)),1-expf(-dt*(wheel?8.7f:12.3f)));
     float rot=vel*tanf(steer)*dt/2.63f;
     float h=yaw+rot;
     P q=at+facing(yaw+rot*.5f)*(vel*dt);
     auto n=asphaltNear(q);
     if(n.i>=0){
       float edge=edges[n.i].width-.85f;
       if(n.dist>edge){
         // Keep reverse and steering available at a verge. Slide along it when approaching obliquely.
         P outward=norm(q-n.q);float into=simd_dot(outward,q-at);
         if(into>0)q-=outward*min(into,n.dist-edge);
         float course=abs(simd_dot(outward,facing(h)));
         if(into>0)vel*=expf(-dt*course*8);
         if(into>0&&course>.93)vel=0;
       }
       if(asphaltNear(q).dist<=max(2.36f,asphaltNear(at).dist+.002f)&&dry(q)){at=q;yaw=h;}else vel=0;
     }else vel=0;
   }
   at=on(at);
   roll=remainderf(roll+vel*dt/.352f,tau);trip+=abs(vel)*dt;
   tilt=mix(tilt,clamp((vel-oldVel)/dt*.0022f,-.024f,.013f),1-expf(-dt*8));
   lean=mix(lean,clamp(vel*vel*steer*.00155f,-.041f,.041f),1-expf(-dt*6.4f));
 }
} suv;
// Shortest walk around the parked car. A road centreline may run under it.
void bypassParkedCar(vector<P> &path){
 if(suv.active||len(suv.at)<1||path.size()<2)return;
 P forward=facing(suv.yaw),side=lateral(forward);
 auto crossing=[&](P a,P b){
   if((min(a.x,b.x)>suv.at.x+3||max(a.x,b.x)<suv.at.x-3)||
      (min(a.z,b.z)>suv.at.z+3||max(a.z,b.z)<suv.at.z-3))return false;
   float lo=0,hi=1;
   auto clip=[&](P axis,float margin){
     float x=simd_dot(a-suv.at,axis),dx=simd_dot(b-a,axis);
     if(abs(dx)<.0001f)return abs(x)<margin;
     float u=(-margin-x)/dx,v=(margin-x)/dx;
     lo=max(lo,min(u,v));hi=min(hi,max(u,v));return lo<hi;
   };
   return clip(forward,2.59f)&&clip(side,1.34f);
 };
 if(suv.inside(path[0]))return;
 if(suv.inside(path.back()))path.back()=suv.exitPoint();
 for(size_t i=1;i<path.size();++i){
   if(!crossing(path[i-1],path[i]))continue;
   while(i+1<path.size()&&suv.inside(path[i]))path.erase(path.begin()+i);
   P q[6]={path[i-1],path[i]};
   for(int a=0;a<4;a++)q[a+2]=on(suv.at+side*(a&1?1.49:-1.49)+forward*(a&2?2.78:-2.78));
   float d[6]={0,1e9,1e9,1e9,1e9,1e9};
   int prev[6]={-1,-1,-1,-1,-1,-1};
   for(int pass=0;pass<5;pass++)for(int a=0;a<6;a++)if(d[a]<1e8)
    for(int b=1;b<6;b++){
      if(a==b||crossing(q[a],q[b]))continue;
      float cost=d[a]+hd(q[a],q[b])+(b>1&&(!dry(q[b])||entranceBlocked(q[b]))?30.f:0.f);
      if(cost<d[b]){d[b]=cost;prev[b]=a;}
    }
   size_t n=0;
   for(int k=prev[1];k>0;k=prev[k]){path.insert(path.begin()+i,q[k]);++n;}
   i+=n;
 }
}
P roadForward(){
 P f=facing(suv.yaw);
 return unit(on(suv.at+f*1.34)-on(suv.at-f*1.34));
}
