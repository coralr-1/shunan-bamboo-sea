// Planar distance to a rounded oriented box, height tested at the nearest point.
// A post is a disk, a handrail a swept circle with a sloping centre line.
// The broad phase is built once, after all local-to-world transforms are known.
namespace walkspace {
constexpr float radius=.365f, shoulder=1.79f, stepHeight=.31f, skin=.004f;
struct Contact {float depth=0;P normal=O;int id=-1;};
struct Solid {
 P c,u;
 float a,b,r,h,grade;
 int owner;
 void test(P p,Contact &hit,int id)const{
   P v=p-c,w=lateral(u);
   float x=simd_dot(v,u),z=simd_dot(v,w),ex=abs(x)-a,ez=abs(z)-b;
   float gap=radius+r;
   if(ex>=gap||ez>=gap)return;
   float y=v.y-clamp(x,-a,a)*grade;
   if(y+stepHeight>=h||y+shoulder<=-h)return;
   float dx=max(0.f,ex),dz=max(0.f,ez),d=sqrtf(dx*dx+dz*dz);
   float depth=gap-d-min(0.f,max(ex,ez));
   if(depth<=hit.depth)return;
   P n=d>.00001f?(u*copysignf(dx,x)+w*copysignf(dz,z))/d:
              ex>ez?u*copysignf(1.f,x):w*copysignf(1.f,z);
   hit={depth,n,id};
 }
};
vector<Solid> barriers;
unordered_map<int,vector<int>> buckets;
constexpr float cell=3.f;
int key(int x,int z){return z*8192+x;}
int owner=-1;
int transform=0;
P point(P p){
 if(transform==1)return p+towerBase+Y*.14;
 if(transform==2)return marks[10]+fromFort(p-marks[10]);
 return p;
}
void insert(Solid s){
 int id=barriers.size();barriers.push_back(s);
 float dx=abs(s.u.x)*s.a+abs(s.u.z)*s.b+s.r+radius+.04f;
 float dz=abs(s.u.z)*s.a+abs(s.u.x)*s.b+s.r+radius+.04f;
 for(int z=int((s.c.z-dz)/cell);z<=int((s.c.z+dz)/cell);++z)
   for(int x=int((s.c.x-dx)/cell);x<=int((s.c.x+dx)/cell);++x)buckets[key(x,z)].push_back(id);
}
Solid span(P a,P b,float r,float extra=0){
 P d=b-a;float l=len(d);
 bool upright=l<.012f||l<abs(d.y)*.17f;
 if(upright)return {(a+b)*.5,X,0,0,r+l*.5f,abs(d.y)*.5f+extra,0,owner};
 return {(a+b)*.5,norm(d),l*.5f,0,r,extra+r,d.y/l,owner};
}
void pipe(P a,P b,float ra,float rb,int m){
 float r=max(ra,rb);if(r<.024f||m==4||m==6||m==2)return;
 // Broad, shallow circular steps are floor surfaces.
 if(r>1.3f&&abs(a.y-b.y)<.26f)return;
 insert(span(point(a),point(b),r));
}
void block(P p,P u,P v,P w,int m){
 // Choose an axis following the horizontal run, retaining the rise of rails.
 if(abs(u.y)>abs(v.y)&&abs(u.y)>len(u))swap(u,v);
 if(abs(w.y)>abs(v.y)&&abs(w.y)>len(w))swap(w,v);
 if(len(u)<len(w))swap(u,w);
 float a=len(u),b=len(w),h=abs(v.y);
 if(a<.018f||h<.014f||m==4)return;
 if((h<.13f||m==17||(h<.20f&&b>1.3f))&&b>.13f&&a>.85f)return; // paving, treads, deck boards
 if(transform==2&&h>1.22f&&b<.16f&&a>1.7f)return; // deep supports under arch steps
 P c=point(p),axis=norm(point(p+u)-c);
 insert({c,axis,a,b,0,h+abs(w.y),u.y/a,owner});
}
void begin(){
 barriers.clear();buckets.clear();transform=0;owner=-1;collectSolids=true;
}
void finish(){collectSolids=false;}
Contact statics(P p){
 Contact best;auto i=buckets.find(key(int(p.x/cell),int(p.z/cell)));
 if(i!=buckets.end())for(int id:i->second)barriers[id].test(p,best,id);
 return best;
}
}
