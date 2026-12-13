from rig import *
def mh():
 V=[];G={};uv=[]
 for s in open('来源/base.obj'):
  a=s.split()
  if not a:continue
  if a[0]=='v':V.append([float(c)for c in a[1:4]])
  if a[0]=='vt':uv.append([float(c)for c in a[1:3]])
  if a[0]=='g':L=G.setdefault(a[1],[])
  if a[0]=='f':L.append([int(c.split('/')[0])-1 for c in a[1:]])
 V=np.array(V)
 J={k:V[np.unique(q)].mean(0) for k,q in G.items() if k.startswith('joint-')}
 return V,np.array(G['body']),J
if __name__=='__main__':
 V,Q,J=mh()
 for k,a in J.items():
  if k.startswith('joint-l-') and any(c in k for c in ['hand','finger','arm','elbow']):print(k[8:],a.round(3))
 P,N,T,I,imgs=glb('head')
 from PIL import Image
 for i,t in enumerate(imgs):
  Image.open(io.BytesIO(t)).save('/tmp/zh7/face'+str(i)+'.jpg')
 for a in np.arange(-.92,1.,.08):
  m=P[abs(P[:,1]-a)<.045];print(round(a,3),np.round(m[:,[0,2]].min(0),3),np.round(m[:,[0,2]].max(0),3))
