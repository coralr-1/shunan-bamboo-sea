namespace walkspace {
// Only load grove cells touching the player. Keep them independent of render
// distance, view direction and eviction from the GPU's mesh cache.
struct Grove {int x=-1,z=-1;vector<Solid> stems;};
Grove groves[64];
Grove &grove(int x,int z){
 auto &g=groves[(x&7)+8*(z&7)];
 if(g.x!=x||g.z!=z){
   auto state=rng;g.x=x;g.z=z;g.stems.clear();
   thicket(x,z,0,&g.stems);rng=state;
 }
 return g;
}
Contact contact(P p,bool car=true){
 Contact hit=statics(p);
 if(car&&!suv.active&&abs(p.x-suv.at.x)<3.2f&&abs(p.z-suv.at.z)<3.2f){
   Solid vehicle{suv.at+Y*.91f,facing(suv.yaw),2.235f,.973f,0,.94f,0,-4};
   vehicle.test(p,hit,-4);
 }
 // clearTrack leaves the central walking lane free of trunks.
 if(nearRoad(p).dist>1.31f){
   for(int z=int((p.z-1.42f)/16);z<=int((p.z+1.42f)/16);z++)
    for(int x=int((p.x-1.42f)/16);x<=int((p.x+1.42f)/16);x++){
     for(auto &s:grove(x,z).stems)if(abs(p.x-s.c.x)<1.17f&&abs(p.z-s.c.z)<1.17f)s.test(p,hit,s.owner);
    }
 }
 return hit;
}
bool vacant(P p,bool car=true){
 return dry(p)&&!entranceBlocked(p)&&contact(p,car).depth<.0005f;
}
bool allowed(P start,P end){
 if(onLookout(start)&&!onLookout(end)&&simd_dot(start-marks[15],lookoutDir)>2.f)return false;
 if((onRing(start)||deck(nearRoad(start)))&&!onRing(end)&&!deck(nearRoad(end))&&start.y-end.y>1.5)return false;
 return !entranceBlocked(end)&&dry(end);
}
// Step within the body radius so a thin railing cannot be skipped by a sprint.
// Solve the penetration along its normal and preserve the tangential motion.
// If two opposing faces trap the solver, retain the last clear position.
P slide(P p,P move){
 P target=on(safe(p+flat(move)));
 for(int i=0;i<6;i++){
   Contact hit=contact(target);
   if(hit.depth<=.0004f)break;
   if(hit.depth>len(move)+.012f)return p;
   if(i==0&&simd_dot(move,hit.normal)<-.975f*len(move)){
     float advance=max(0.f,-simd_dot(move,hit.normal)-hit.depth-skin);
     target=on(p-hit.normal*advance);break;
   }
   target=on(target+hit.normal*(hit.depth+skin));
 }
 if(hd(target,p)>len(move)+.006f||contact(target).depth>.0005f||!allowed(p,target))return p;
 return target;
}
P moveFoot(P p,P dest){
 P delta=flat(dest-p);
 if(len(delta)<.0001f)return p;
 int steps=max(1,int(ceilf(len(delta)/.095f)));
 for(int i=0;i<steps;i++){
   P next=slide(p,delta/float(steps));
   if(hd(next,p)<.00012f)break;
   p=next;
 }
 return p;
}
// Every leg is swept separately so fast travel follows the bend, including
// the short connection from an arbitrary point off the marked path.
bool freeLeg(P from,P to){
 int n=max(1,int(ceilf(hd(from,to)/.17f)));
 for(int k=1;k<=n;k++){
   P q=from+(to-from)*(float(k)/n);
   if(contact(on(q)).depth>.0005f)return false;
 }
 return true;
}
// Rejoin the same route past a blocked corner or a car. Only run this local
// search when an actual sweep failed, never while hovering on the map.
bool detour(P start,Route &route){
 constexpr int S=97,mid=S/2,origin=mid*S+mid;
 constexpr float step=.43f;
 int resume=route.ptr;
 P end=start;
 for(;resume<route.path.size();++resume){
   P goal=route.path[resume];float d=hd(start,goal);
   end=on(d>11?start+norm(goal-start)*11:goal);
   if(vacant(end)&&(d>=4||resume+1==route.path.size()))break;
 }
 if(resume>=route.path.size()||hd(end,start)<.15f)return false;
 auto at=[&](int i){return on(start+X*((i%S-mid)*step)+Z*((i/S-mid)*step));};
 auto accessible=[&](P a,P b){
   if(abs(b.y-a.y)>.54f||!vacant(b)||!allowed(a,b))return false;
   int n=max(1,int(ceilf(hd(a,b)/.135f)));
   for(int i=1;i<n;i++)if(!vacant(on(a+(b-a)*(float(i)/n))))return false;
   return true;
 };
 vector<float> cost(S*S,1e9);vector<int> previous(S*S,-1);
 priority_queue<pair<float,int>> heap;heap.push({-hd(start,end),origin});cost[origin]=0;
 for(int k=0;k<4400&&!heap.empty();k++){
   auto [neg,i]=heap.top();heap.pop();P p=at(i);
   if(-neg>cost[i]+hd(p,end)+.002f)continue;
   if(hd(p,end)<1.02f&&accessible(p,end)){
     vector<P> path;
     while(i!=origin){path.push_back(at(i));i=previous[i];}
     reverse(path.begin(),path.end());
     if(hd(end,route.path[resume])>.05f)path.push_back(end);
     auto it=route.path.erase(route.path.begin()+route.ptr,route.path.begin()+resume);
     route.path.insert(it,path.begin(),path.end());
     return !path.empty()||resume!=route.ptr;
   }
   for(int dz=-1;dz<=1;dz++)for(int dx=-1;dx<=1;dx++){
     int x=i%S+dx,z=i/S+dz;
     if(x<0||x>=S||z<0||z>=S)continue;
     int j=z*S+x;float next=cost[i]+(dx&&dz?step*1.414214f:step);
     if(next>=cost[j])continue;
     P q=at(j);if(!accessible(p,q))continue;
     cost[j]=next;previous[j]=i;heap.push({-next-hd(q,end),j});
   }
 }
 return false;
}
}
bool clearExit(P q){return walkspace::vacant(q,false);}
