"""Build seamless skin weights and cyclic body poses for the native renderer."""
from rig import *
from scipy.ndimage import gaussian_filter1d
from scipy.interpolate import CubicSpline
from scipy.spatial.transform import Rotation
from scipy.sparse.csgraph import dijkstra
def sat(x):return np.clip(x,0.,1.)
def curve(x):
 x=sat(x);return x*x*(3-2*x)
def vec(x):return x/np.linalg.norm(x)
def frame(x,y):
 y=vec(y);z=vec(np.cross(x,y));return np.column_stack((np.cross(y,z),y,z))
def aim(a,b):
 axis=np.cross(vec(a),vec(b));return Rot.from_rotvec(vec(axis)*np.arcsin(min(1.,np.linalg.norm(axis))) if np.linalg.norm(axis)>.00001 and a@b>=0 else vec(axis)*np.arccos(np.clip(vec(a)@vec(b),-1,1)) if np.linalg.norm(axis)>.00001 else np.zeros(3)).as_matrix()
P,N,T,I,tex=glb('chinese-man-in-casual-clothes')
BP,BN,BT,BI,btex=glb('bag')
for name,L in [('trekker',tex),('ruck',btex)]:
 for j,k in enumerate(['albedo','rough','normal']):Path('../assets/'+name+'_'+k+'.jpg').write_bytes(L[j])
P[:,1]-=P[:,1].min();P[:,[0,2]]*=-1;N[:,[0,2]]*=-1
# One continuous GLB surface includes small fused sleeve-to-flank bridges.
# Split the sleeves in the underarm, then cap both resulting surfaces.
X,Y,Z=P.T;D=abs(X)
arm=(Y>.721)&(Y<1.375)&(D > .222-.052*sat((Y-1)/.33)+.88*np.maximum(0,abs(Z-.044)-.066))
arm|=(Y>.704)&(Y<1.003)&(D>.219)
I0=I.copy();bridge=(arm[I].any(1)&(~arm[I]).any(1))&(Y[I].mean(1)<1.342)
I=I[~bridge].copy()
# Index duplicate UV seams by shared spatial position.
V,ids,A=adjacency(P,I)
x,y,z=V.T
absolute=np.abs(x)
w=np.zeros((len(V),15))
def weight(b,amt):
 w[:,b]=amt
legs=curve((1.045-y)/.259)
head=curve((y-1.54)/.118)
sleeve=curve((absolute-.121)/.133)*curve((1.629-y)/.215)*curve((y-.761)/.15)
sel=np.zeros(len(V),bool);sel[ids[arm]]=True
sleeve=np.where(y<1.342,sel*1.,sleeve)
sleeve=np.where((y<1.365)&sel,1.,sleeve)
arms=np.where(y>1.342,sleeve*curve((1.63-y)/.137),sleeve)
legs=legs*(1-arms)
base=1-arms-legs
weight(0,base*(1-curve((y-1.015)/.29)))
weight(1,base*curve((y-1.015)/.29)*(1-head));weight(2,base*head)
for k,s in enumerate([-1,1]):
 a=(x*s>0);j=3+6*k
 knee=curve((.656-y)/.195);foot=curve((.219-y)/.135)
 elbow=curve((1.315-y)/.20);hand=curve((.966-y)/.104)
 weight(j,a*legs*(1-knee));weight(j+1,a*legs*knee*(1-foot));weight(j+2,a*legs*foot)
 weight(j+3,a*arms*(1-elbow));weight(j+4,a*arms*elbow*(1-hand));weight(j+5,a*arms*hand)
M=diags(1/np.maximum(np.asarray(A.sum(1)).reshape(-1),1))@A
for _ in range(5):w=w*.53+(M@w)*.47
w=w[ids];w/=np.maximum(.001,w.sum(1)[:,None])
print('mesh',len(P),len(I),'removed',bridge.sum(),'isolated',sum(w.sum(1)<.9))
# Retain a separate skin fill only on the previously welded inner sleeve.
edge={}
for a,b in zip(I.ravel(),np.roll(I,-1,1).ravel()):
 key=tuple(sorted((ids[a],ids[b])))
 if key in edge:edge.pop(key)
 else:edge[key]=(a,b)
panels=[];extra=[];ew=[];en=[]
for s in [-1,1]:
 for side in [0,1]:
  edges=[(a,b) for a,b in edge.values() if arm[a]==side and X[a]*s>.09 and .95<Y[a]<1.4]
  if not edges:continue
  # Cap each missing strip with a shallow convex inset towards the other surface.
  point=np.mean(P[np.ravel(edges)],0)+np.array([.057*s*(1-2*side),0,0])
  j=len(P)+len(extra);extra.append(point);en.append([s*(1-2*side),0,0]);ew.append(w[np.ravel(edges)].mean(0))
  for a,b in edges:panels.append([a,b,j])
P=np.vstack((P,extra));w=np.vstack((w,ew));N=np.vstack((N,en));T=np.vstack((T,np.zeros((len(extra),2))))
# Pack lies behind the spine. Straps are positioned separately in C++.
BP=BP*np.array([.342,.337,.278])+np.array([0,1.31,.282])
hips=np.array([0,1.012,.025]);chest=np.array([0,1.41,.054]);neck=np.array([0,1.627,.037])
def points(s):
 return [np.array(q)*[s,1,1] for q in [[.101,.976,.028],[.116,.544,.024],[.137,.111,.063],[.207,1.49,.064],[.273,1.205,.058],[.28,.914,-.026]]]
def tf(rot,org,to):return np.column_stack((rot,to-rot@org))
eye=np.eye(3)
def pose(m=None,angle=0,kind='idle'):
 idle=m is None;boat=kind=='boat'
 style={'turn':1,'look':2,'free':3,'camera':4,'peace':5,'strap':6}.get(kind,0)
 natural=style in (5,6)
 if idle:
  a=angle*math.tau
  L=Rot.from_euler('z',.007*np.sin(a)).as_matrix()
  U=Rot.from_euler('xyz',[-.118+.083*np.cos(a) if boat else -.008*np.cos(a),.045*np.sin(a),.012*np.cos(a)]).as_matrix()
  base=hips.copy()
  H=Rot.from_euler('yx',[.19*np.sin(a),.047*np.cos(2*a)]).as_matrix()
  if not boat:
   L=Rot.from_euler('xz',[.005,.046]).as_matrix()
   U=Rot.from_euler('xyz',[-.043+.013*np.cos(a),[.095,.34,-.16,.026,0,-.17,.23][style],-.059]).as_matrix()
   H=Rot.from_euler('yx',[[.108*np.sin(a),.88,-.39,.24,0,.088,.05][style],[-.046+.041*np.cos(a),.066,.36,.19,-.034,-.083,-.044][style]]).as_matrix()
 else:
  L=frame(m['RightUpLeg']-m['LeftUpLeg'],m['Spine1']-m['Hips'])
  U=frame(m['RightArm']-m['LeftArm'],m['Head']-m['Spine1'])
  H=Rot.from_rotvec(Rot.from_matrix(U).as_rotvec()*[.48,.21,.45]).as_matrix()
  base=np.array([.28*(m['Hips'][0]-(m['LeftFoot'][0]+m['RightFoot'][0])*.5),hips[1],0])
  if kind=='run':base[1]+=.032*np.cos(2*math.tau*(angle-.39))
  elif kind=='jog':base[1]+=.014*np.cos(2*math.tau*(angle-.36))
 c=base+L@(chest-hips)
 matrices=[tf(L,hips,base),tf(U,chest,c),tf(H,neck,c+U@(neck-chest))]
 for i,(s,prefix) in enumerate([(-1,'Left'),(1,'Right')]):
  thigh,knee,ankle,shoulder,elbow,wrist=points(s)
  joint=base+L@(thigh-hips)
  socket=c+U@(shoulder-chest)+[s*.013,0,0]
  if idle:
   upper=Rot.from_euler('xyz',[-.025+.118*s,.13*s,s*.034]).as_matrix()
   lower=Rot.from_euler('xy',[.008+.097*s,-s*.13]).as_matrix()
   boot=Rot.from_euler('y',-.17*s).as_matrix()
   arm=Rot.from_euler('x',s*.025*np.sin(a)).as_matrix()
   fore=Rot.from_euler('x',s*.035*np.sin(a)).as_matrix()
  else:
   v=lambda a,b:m[prefix+b]-m[prefix+a]
   up=v('UpLeg','Leg');low=v('Leg','Foot')
   upper=aim(knee-thigh,up);lower=aim(ankle-knee,low)
   toe=vec(v('Foot','ToeBase'))
   # Recover pitch through vertical, so a high heel does not flip the shoe by 180 degrees.
   boot=Rot.from_euler('xy',[np.arctan2(toe[1],-toe[2])+.255,np.clip(-toe[0]*.83,-.23,.23)]).as_matrix()
   a1=v('Arm','ForeArm');a2=v('ForeArm','Hand')
   a1[0]=s*max(.053,s*a1[0]+.018)
   a2[0]=s*max(-.084,s*a2[0]*.63)
   if kind!='walk':a2[1]+=.056
   arm=aim(elbow-shoulder,a1);fore=aim(wrist-elbow,a2)
  if idle and not boat:
   ax=[[-.025,-.03],[-.38,-.029],[.03,-.33],[-.032,.91],[-.66,-.81],[-.11,.45],[-.06,.08]][style][i]
   az=[[.021,.001],[.12,.0],[.02,.089],[.025,1.16],[.25,.25],[.03,.22],[.06,.09]][style][i]
   bx=[[.16,.295],[.52,.194],[.09,.47],[.27,1.07],[1.86,1.86],[.31,1.74],[.35,1.45]][style][i]
   bz=[[-.061,-.053],[-.21,-.062],[-.01,-.15],[-.063,1.59],[-.39,-.39],[-.102,-.54],[-.08,-.24]][style][i]
   arm=Rot.from_euler('xz',[ax+.019*np.sin(a),s*az]).as_matrix()
   fore=Rot.from_euler('xz',[bx+.021*np.sin(a),s*bz]).as_matrix()
  if boat or style==4 or (natural and s>0):
   cuff=np.array([s*.286,.948,-.018])
   grip=np.array([.46,1.18+.115*np.cos(a),-.31-.26*np.sin(a)])
   shaft=vec(np.array([.47,-1.,.28-.41*np.sin(a)]))
   target=grip-(.417 if s<0 else 0)*shaft
   if style==4:target=np.array([.147,1.65,-.101]) if s>0 else np.array([-.093,1.588,-.197])
   if style==5:target=np.array([.244,1.501+.007*np.cos(a),-.212])
   if style==6:target=c+U@([.196,1.249,-.137]-chest)
   line=vec(target-socket);l1=np.linalg.norm(elbow-shoulder);l2=np.linalg.norm(wrist-elbow)+.109
   if not boat:l2=np.linalg.norm(cuff-elbow)
   dist=min(l1+l2-.001,np.linalg.norm(target-socket))
   advance=(dist**2+l1*l1-l2*l2)/(2*dist)
   pole=vec(np.cross(line,np.cross(np.array([s,-1.,.3]),line)))
   q=socket+line*advance+pole*math.sqrt(max(.0,l1*l1-advance*advance))
   arm=aim(elbow-shoulder,q-socket);fore=aim((wrist if boat else cuff)-elbow,target-q)
  kneep=joint+upper@(knee-thigh);anklep=kneep+lower@(ankle-knee)
  elbowp=socket+arm@(elbow-shoulder);wp=elbowp+fore@(wrist-elbow)
  hand=fore
  matrices.extend([tf(upper,thigh,joint),tf(lower,knee,kneep),tf(boot,ankle,anklep),tf(arm,shoulder,socket),tf(fore,elbow,elbowp),tf(hand,wrist,wp)])
 result=np.array(matrices)
 soles=[]
 for j,s in [(5,-1),(11,1)]:
  pts=P[(P[:,0]*s>0)&(P[:,1]<.19)]
  soles.append(np.min(np.sum(pts*result[j,1,:3],axis=1)+result[j,1,3]))
 result[:,1,3]-=min(soles)
 if kind=='run':result[:,1,3]+=.055*max(0.,-np.cos(2*math.tau*(angle-.155)))**2
 return result
def clips(num=48):
 yield np.array([pose(None,i/num) for i in range(num)])
 for name,src,start,end in [('walk','02_01',133,264),('jog','02_03',47,139),('run','09_01',-11,78)]:
  p,r=bvh(src)
  if start<0:start+=int((end-start)/2);end+=int((end-start)*1.)
  if name=='run':start,end=33,122
  keys={key:CubicSpline(np.arange(len(val)),val)(np.linspace(start,end,num+1)) for key,val in p.items()}
  frames=np.array([pose({k:v[j].copy() for k,v in keys.items()},j/num,name) for j in range(num+1)])
  error=frames[-1]-frames[0]
  frames=frames[:-1]-(np.arange(num)/num-.5)[:,None,None,None]*error
  if name=='run':frames=np.roll(frames,num//2,axis=0)
  yield gaussian_filter1d(frames,.79,axis=0,mode='wrap')
 yield np.array([pose(None,i/num,'boat')for i in range(num)])
 for style in ['turn','look','free','camera','peace','strap']:
  yield np.array([pose(None,i/num,style)for i in range(num)])
# Discard the old integrated face and mitts once the new geometry is ready.
mid=P[I].mean(axis=1)
remove=(abs(mid[:,0])>.214)&(mid[:,1]<.959)&(mid[:,1]>.69)
remove|=arm[I].sum(1)>=2
remove|=(abs(mid[:,0])>.185)&(mid[:,1]>1.337)
I=I[(mid[:,1]<1.587)&~remove]
panels=[f for f in panels if not arm[f[0]] and not arm[f[1]]]
# The jacket body stays on the trunk while the separate articulated sleeves follow the arms.
for z in [6,12]:
 w[:,1]+=w[:,z];w[:,z]=0
with open('../assets/walker.bin','wb') as f:
 def store(a,typ='f4'):f.write(np.array(a,dtype='<'+typ).tobytes())
 store([len(P),len(I)*3,len(panels)*3,len(BP),len(BI)*3],'u4')
 store(np.column_stack([P,N,T]))
 ids=np.argsort(-w,1)[:,:4];f.write(np.uint8(ids).tobytes())
 weights=np.take_along_axis(w,ids,axis=1);store(weights/np.maximum(.001,weights.sum(1,keepdims=True)))
 store(I,'u4');store(panels,'u4')
 store(np.column_stack([BP,BN,BT]));store(BI,'u4')
 res=np.array(list(clips()))
 assert np.isfinite(res).all() and res.shape==(11,48,15,3,4)
 store(res)
