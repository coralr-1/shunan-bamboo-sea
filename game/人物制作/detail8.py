"""Portable per-vertex detail for the CC0 character. Mesh illumination is constant in local space."""
from scan7 import *
from PIL import Image
def unit(v):
 return v/np.maximum(np.linalg.norm(v,axis=-1,keepdims=True),1.e-12)
def sat(x):return np.clip(x,0.,1.)
def cavity(P,N,F,radius):
 # Finite distance ambient occlusion, integrate the solid angle of neighboring mesh patches.
 a,b,c=P[F].transpose(1,0,2);T=(a+b+c)/3
 area=np.linalg.norm(np.cross(a-b,a-c),axis=1)*.5
 n=unit(N[F].mean(1));tree=cKDTree(T)
 ao=[]
 for i in range(0,len(P),128):
  X=P[i:i+128];V=N[i:i+128]
  d,j=tree.query(X,min(390,len(n)))
  U=unit(T[j]-X[:,None,:])
  w=sat((U*V[:,None,:]).sum(2)-.026)*sat((-U*n[j]).sum(2))
  f=w*area[j]/(np.pi*d*d+area[j]+1e-10)*sat(1.-(d/radius)**2)
  ao.append(np.exp(-1.48*f.sum(1)))
 return np.concatenate(ao)
p=Path('../assets')
f=open(p/'portrait.bin','rb')
n=np.fromfile(f,'<u4',4)
A=np.fromfile(f,'<f4',n[0]*8).reshape(-1,8)
F=np.fromfile(f,'<u4',n[1]).reshape(-1,3)
H=np.fromfile(f,'<f4',n[2]*8*6).reshape(6,-1,8)
Q=np.fromfile(f,'<u4',n[3]).reshape(-1,3)
out=open(p/'detail8.bin','wb')
def write(v):
 assert np.isfinite(v).all();np.asarray(v,'<f4').tofile(out)
def light(M,F,r):
 a=cavity(M[:,:3].astype(float),M[:,3:6],F,r);write(a);print(np.round(np.percentile(a,[2,50,95]),3),flush=True)
light(A,F,.207)
for a in H:light(a,Q,.048)
# Bone-local flexion creases at the actual finger joints.
V,G,joints=mh()
wrist=joints['joint-l-hand']
keys=np.array([[joints[f'joint-l-finger-{i}-{j}'] for j in range(1,5)] for i in range(1,6)])
down=unit(keys[1:,0].mean(0)-wrist)
v=unit(keys[1,0]-keys[-1,0]);o=unit(np.cross(down,v));v=np.cross(o,down)
B=np.array([-o,-down,-v])
local=lambda a:np.einsum('ij,...j->...i',B,a-wrist)*.112
keys=local(keys)
# After articulating, vertices keep their order. Match reference surface to each joint arc.
P=H[0,:,:3];crease=np.zeros(len(P));tips=crease.copy()
for i,line in enumerate(keys[1:],1):
 for k in range(3):
  anchor=line[k]
  nearest=P[np.argmin(np.linalg.norm(P-anchor,axis=1))]
  z=anchor[2]
  f=np.exp(-((P[:,2]-z)/.011)**4)
  t=P[:,1]-anchor[1]-.12*(P[:,2]-z)
  crease=np.maximum(crease,f*(np.exp(-(t/.0027)**2)+.37*np.exp(-((t-.0048)/.0019)**2)))
 for j in [3]:
  tips=np.maximum(tips,np.exp(-np.linalg.norm(P-line[j],axis=1)**2/.017**2))
write(np.c_[crease,tips])
# Select hair triangles by sampling existing head albedo. Every ribbon starts on that surface.
tex=np.array(Image.open(p/'faceA.jpg'))
pix=tex[(A[:,7]*(tex.shape[0]-1)).astype(int),(A[:,6]*(tex.shape[1]-1)).astype(int)].astype(float)
x,y,z=A[:,:3].T
hair=(pix[:,0]<79)&((y>.34)|((y>-.12)&(z<.38)&(abs(x)>.305))|((z<.0)&(y>-.35)))
brow=(abs(x)>.078)&(abs(x)<.325)&(y>.221)&(y<.328)&(z>.396)&(pix[:,0]<130)
r=np.random.default_rng(42);strands=[]
for mask,num,sty in [(hair,4360,0),(brow,373,1)]:
 choice=F[mask[F].sum(1)>=2]
 for idx in r.choice(len(choice),num,replace=True):
  tri=choice[idx];co=r.dirichlet([1,1,1]);a=co@A[tri]
  root=a[:3];x,y,z=root;N=unit(a[3:6])
  if sty==0:
   part=1 if x>.113 else -1
   flow=np.array([part*.73,-.65+.78*sat((y-.28)/.43),-.67 if y>.53 else .12])+r.normal(0,.15,3)
   L=r.uniform(.033,.103);w=r.uniform(.00068,.00213);arc=r.uniform(.003,.014)
   if r.random()<.12:arc*=2.
  else:
   flow=np.array([np.sign(x),(.26-abs(x))*4,.0])+r.normal(0,.13,3)
   L=r.uniform(.012,.036);w=r.uniform(.00045,.0018);arc=.004
  T=unit(flow-N*(N@flow));tone=r.uniform(.43,1.14) if not sty else r.uniform(.86,1.43)
  strands.append(np.r_[root,N,T,L,w,arc,tone])
print('strands',len(strands));np.array([len(strands)],'<u4').tofile(out);write(strands)
