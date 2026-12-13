import os,math,struct,json,io
import numpy as np
from pathlib import Path
from scipy.spatial.transform import Rotation as Rot
from scipy.sparse import coo_matrix,diags
from scipy.sparse.csgraph import connected_components
from scipy.spatial import cKDTree
os.chdir(Path(__file__).parent)
def glb(file):
 b=Path('来源/'+file+'.glb').read_bytes()
 end=20+struct.unpack_from('<I',b,12)[0]
 d=json.loads(b[20:end])
 def buffer(i):
  v=d['bufferViews'][i];a=end+8+v.get('byteOffset',0)
  return b[a:a+v['byteLength']]
 def array(i,n,ty='f4'):
  a=d['accessors'][i];return np.frombuffer(buffer(a['bufferView']),dtype=ty,count=a['count']*(1 if i==3 else n)).reshape(-1,n).copy()
 P,N,T,I=array(0,3),array(1,3),array(2,2),array(3,3,'u4')
 tex=[buffer(z['bufferView']) for z in d['images']]
 return P,N,T,I,tex
def adjacency(P,faces):
 V,ids=np.unique(P.round(4),axis=0,return_inverse=True)
 ids=ids.ravel();I=ids[faces]
 a=I.flatten();b=np.roll(I,-1,1).flatten()
 A=coo_matrix((np.ones(len(a)),(a,b)),shape=(len(V),len(V))).tocsr()
 A=A+A.T;A.data[:]=1.
 return V,ids,A
def bvh(file):
 lines=Path('来源/'+file+'.bvh').read_text().splitlines();names=[];parents=[];offsets=[];stack=[];orders=[]
 for i,s in enumerate(lines):
  parts=s.split()
  if not parts:continue
  if parts[0]=='MOTION':break
  if parts[0] in ['ROOT','JOINT','End']:
   k=len(names) if parts[0]!='End' else -1
   if k>=0:
    names.append(parts[1]);parents.append(stack[-1] if stack else -1)
   stack.append(k)
  if parts[0]=='}':stack.pop()
  if parts[0]=='OFFSET' and stack[-1]>=0:offsets.append(np.array([float(i) for i in parts[1:]]))
  if parts[0]=='CHANNELS':orders.append(''.join(i[0] for i in parts[-3:]))
 frames=np.loadtxt(lines[i+3:])[1:]
 p={};r={}
 for k,n in enumerate(names):
  rot=Rot.from_euler(orders[k],frames[:,3+3*k:6+3*k],degrees=True)
  if k==0:p[n]=frames[:,:3];r[n]=rot
  else:
   parent=names[parents[k]];p[n]=p[parent]+r[parent].apply(offsets[k]);r[n]=r[parent]*rot
 delta=p['Hips'][-1]-p['Hips'][0];yaw=math.atan2(delta[0],delta[2])
 basis=Rot.from_euler('y',math.pi-yaw)
 scale=.442/np.linalg.norm(offsets[names.index('LeftLeg')])
 for n in names:p[n]=basis.apply(p[n])*scale;r[n]=basis*r[n]
 return p,r
if __name__=='__main__':
 P,N,T,I,tex=glb('chinese-man-in-casual-clothes')
 P[:,1]-=P[:,1].min()
 V,ids,A=adjacency(P,I)
 _,cc=connected_components(A)
 print('parts',len(V),np.sort(np.bincount(cc))[-12:])
 for y in np.arange(.82,1.56,.088):
  a=V[(abs(V[:,1]-y)<.036)&(V[:,0]>.06),:]
  print('%.2f'%y,[(round(float(z),2),len(a[abs(a[:,0]-z)<.01]))for z in np.arange(.14,.31,.02)])
 from scipy.signal import find_peaks
 for file in ['02_01','02_03','09_01']:
  p,r=bvh(file);a=p['LeftFoot']-p['Hips'];b=p['RightFoot']-p['Hips']
  print(file,len(a),'leg',np.round(np.mean(a,axis=0),2),'left peaks',find_peaks(-a[:,2],distance=38)[0],'right peaks',find_peaks(-b[:,2],distance=38)[0]);print(np.round(np.array([a[:,2],b[:,2],p['LeftFoot'][:,1],p['RightFoot'][:,1]])[:,::15],2))
 for k in ['Hips','Spine1','Head','LeftArm','LeftForeArm','LeftHand','LeftFoot','LeftUpLeg','LeftToeBase']:print(k,np.round(p[k][52]-p['Hips'][52],3))
