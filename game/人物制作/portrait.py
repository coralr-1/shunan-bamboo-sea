"""Generate head and independent five-digit hand poses. CC0 sources in 来源, attribution in 署名.txt."""
from scan7 import *
from scipy.sparse import csr_matrix
def unit(v):
 return v/np.maximum(np.linalg.norm(v,axis=-1,keepdims=True),1.e-10)
def smooth(v):
 x=np.clip(v,0,1);return x*x*(3-2*x)
def subdivide(p,q):
 # Catmull-Clark limit approximation, shared edges and quad centres
 ends=np.stack([q,np.roll(q,-1,1)],-1).reshape(-1,2)
 e,ix=np.unique(np.sort(ends,1),axis=0,return_inverse=True)
 ix=ix.ravel().reshape(q.shape)
 faces=p[q].mean(1)
 mid=p[e].mean(1)
 def sumat(a,ids,n):
  b=np.zeros((n,3));np.add.at(b,ids,a);return b
 n=len(p);j=len(e)
 fc=sumat(faces[:,None,:],ix,j)
 edges=(fc+2*mid)*.25
 boundary=np.bincount(ix.ravel())<2
 edges[boundary]=mid[boundary]
 count=np.bincount(q.ravel()).reshape(-1,1)
 verts=(sumat(faces[:,None,:],q,n)/count+2*sumat(mid[:,None,:],e,n)/count+(count-3)*p)/count
 border=np.unique(e[boundary]);verts[border]=p[border]
 out=np.stack([q,ix+n,np.broadcast_to((n+j+np.arange(len(q)))[:,None],q.shape),np.roll(ix,1,1)+n],2)
 return np.vstack([verts,edges,faces]),out.reshape(-1,4)
def hand():
 v,q,joints=mh()
 wrist=joints['joint-l-hand']
 keys=np.array([[joints[f'joint-l-finger-{i}-{j}'] for j in range(1,5)] for i in range(1,6)])
 down=unit(keys[1:,0].mean(0)-wrist)
 f=unit(keys[1,0]-keys[-1,0]);o=unit(np.cross(down,f));f=np.cross(o,down)
 B=np.array([-o,-down,-f])
 local=lambda p:np.einsum('ij,...j->...i',B,p-wrist)*.112
 keys=local(keys)
 V=local(v)
 sel=(V[:,1]<.040)&(V[:,1]>-.26)&(abs(V[:,0])<.126)&(abs(V[:,2])<.135)
 q=q[sel[q].all(1)]
 ids,map0=np.unique(q,return_inverse=True);p,q=subdivide(V[ids],map0.reshape(q.shape))
 # Label finger ends by centreline and propagate along mesh topology to avoid double assignments at webbing.
 samples=[]
 for line in keys:samples.append(np.vstack([np.linspace(a,b,13) for a,b in zip(line,line[1:])]))
 dist=np.stack([cKDTree(l).query(p)[0] for l in samples],axis=1)
 finger=dist.argmin(1)
 e=np.stack([q,np.roll(q,-1,1)],-1).reshape(-1,2)
 mat=coo_matrix((np.ones(len(e)),e.T),shape=(len(p),len(p))).tocsr()
 mat=mat+mat.T;mat.data[:]=1.
 mat=diags(1/np.maximum(1,mat.sum(1).A1))@mat
 membership=np.eye(5)[finger]
 for i in range(3):membership=.57*membership+.43*(mat@membership)
 F=np.vstack((q[:,[0,1,2]],q[:,[0,2,3]])).copy()
 # Keep outward-facing normals even if base hand axes are mirrored.
 def normals(P):
  a,b,c=P[F].transpose(1,0,2);n=np.cross(b-a,c-a)
  N=np.zeros_like(P)
  for i in range(3):np.add.at(N,F[:,i],n)
  return unit(N)
 if (p*normals(p)).sum()<0:F=F[:,::-1]
 # Closest-bone coordinates travel with the original vertex through every grip.
 # Distance from tip and tangent frame on all five digits.
 uv=np.zeros((len(p),5))
 for fingerId,L in enumerate(keys):
  along=unit(L[-1]-L[-2]);dorsal=np.array([1.,0,0]) if fingerId else np.array([-.45,.2,-.91])
  side=unit(np.cross(along,dorsal));dorsal=unit(np.cross(side,along))
  zone=finger==fingerId
  alongDist=np.sum((p-L[-1])*along,axis=1);rim=np.percentile(alongDist[zone],99.7)
  shaft=unit(L[-1]-L[0]);axial=np.sum((p-L[0])*shaft,axis=1)
  knuckle=np.abs(axial[:,None]-np.sum((L[:3]-L[0])*shaft,axis=1)).min(axis=1)
  creases=np.exp(-(knuckle/.0026)**2)+.36*np.exp(-((knuckle-.0049)/.0017)**2)
  near=smooth((axial+.009)/.026)
  detail=np.c_[rim-alongDist,np.sum((p-L[-1])*side,axis=1),np.sum((p-L[-1])*dorsal,axis=1),near,creases*near]
  uv[zone]=detail[zone]
 assert np.isfinite(uv).all()
 np.asarray(uv,'<f4').tofile('../assets/hand9.bin')
 models=[]
 for style in ['rest','running','grip','point','peace','support']:
  changed=p.copy()
  for i,line in enumerate(keys):
   segments=np.linalg.norm(np.diff(line,axis=0),axis=1)
   openfinger=style=='point' and i==1 or style=='peace' and i in (1,2)
   if i==0:
    curve={'rest':.14,'running':.39,'grip':.18,'point':.75,'peace':.65,'support':.25}[style]
    goal=Rot.from_euler('yx',[curve,.15*curve]).apply(line-line[0])+line[0]
    if style in ('peace','point','grip','running'):
     # Thumb opposition, measured from the thenar joint. Keep the pad outside the curled digits.
     bends={'peace':[[-.018,-.022,-.006],[-.025,-.022,.023],[-.006,-.013,.024]],
            'point':[[-.013,-.024,-.002],[-.018,-.025,.024],[.001,-.010,.025]],
            'grip':[[-.018,-.019,-.009],[-.028,-.022,.013],[-.018,-.009,.015]],
            'running':[[-.017,-.021,-.007],[-.017,-.029,.017],[-.007,-.021,.014]]}
     goal=line[0]+np.vstack([np.zeros((1,3)),np.cumsum(unit(np.array(bends[style]))*segments[:,None],axis=0)])
   else:
    t={'rest':.25+.06*i,'running':.64+.07*i,'grip':.98,'point':1.135,'peace':1.135,'support':.53}[style]
    if openfinger:t=.073 if i==1 else .029
    spread=([- .18,-.03,.095,.23][i-1])*(1.-t*.86)
    if style=='peace' and openfinger:spread=-.342 if i==1 else .184
    angles=np.array([.88,2.067,2.91])*t
    if style=='grip' and i==1:angles*=.68
    if style=='peace' and i>=3:
     angles=np.array([1.13,2.51,3.44]) if i==3 else np.array([1.18,2.41,3.32])
     spread=.014 if i==3 else -.06
    vecs=np.stack([-np.sin(angles),-np.cos(angles),np.full(3,spread)],1)
    goal=line[0]+np.vstack([np.zeros((1,3)),np.cumsum(unit(vecs)*segments[:,None],axis=0)])
   dist0=np.sum((p-line[0])*unit(line[-1]-line[0]),axis=1)
   r=smooth((dist0+.017)/.029)
   blends=[1-r]
   for k in (1,2):
    nxt=smooth((dist0-segments[:k].sum()+.008)/.016)
    blends.append(r-nxt);r=nxt
   blends.append(r)
   for h in range(3):
    a=unit(line[h+1]-line[h]);b=unit(goal[h+1]-goal[h])
    axis=np.cross(a,b)
    rot=Rot.from_rotvec(unit(axis)*math.atan2(np.linalg.norm(axis),np.dot(a,b)))
    disp=rot.apply(p-line[h])+goal[h]-p
    changed+=disp*(blends[h+1]*membership[:,i])[:,None]
  # Relax locally at bent knuckles while retaining volume in the finger pads.
  strength=smooth((-p[:,1]-.024)/.064)
  for _ in range(3):
   delta=mat@changed-changed
   changed+=delta*strength[:,None]*.32
   changed-=.18*(mat@changed-changed)*strength[:,None]
  # Round the fingertip pads. Preserve contact at the web and the base of the palm.
  baseN=normals(changed)
  pad=np.exp(-((uv[:,0]-.009)/.008)**2)*smooth((-uv[:,2]+.003)/.011)
  changed+=baseN*(.00095*pad[:,None])
  N=normals(changed)
  # Nail beds / joint creases and subtle capillary colour
  closest=np.linalg.norm(keys[:,None,1:,:]-p[None,:,None,:],axis=-1).min((0,2))
  nail=np.zeros(len(p))
  for i,line in enumerate(keys):
   along=unit(line[-1]-line[-2]);out=unit(np.cross(along,[0,0,-1.]));side=np.cross(along,out)
   rel=p-(line[-1]-along*.003+out*.008)
   nail=np.maximum(nail,smooth((1.2-((np.sum(rel*along,axis=1))/.0071)**2-((np.sum(rel*side,axis=1))/.0052)**2)/.36)*smooth((np.sum(rel*out,axis=1)+.005)/.005))
  models.append(np.column_stack([changed,N,nail,np.exp(-np.square(closest/.013))]))
 print('hand',p.shape,F.shape,p.min(0).round(3),p.max(0).round(3), 'nails',nail.sum())
 return models,F
def head():
 P,N,T,I,L=glb('head')
 for name,img in zip(['faceA','faceR','faceN'],L):Path('../assets/'+name+'.jpg').write_bytes(img)
 # Keep only head and neck. Lower rim disappears inside the clothing collar.
 I=I[P[I,1].mean(1)>-.877]
 return np.column_stack([P,N,T]),I
if __name__=='__main__':
 h,hi=head();m,f=hand()
 with open('../assets/portrait.bin','wb') as out:
  def put(a,t='f4'):
   assert np.isfinite(a).all();out.write(np.array(a,dtype='<'+t).tobytes())
  put([len(h),hi.size,len(m[0]),f.size],'u4')
  put(h);put(hi,'u4');put(m);put(f,'u4')
