from scipy.ndimage import distance_transform_edt as edt, gaussian_filter,label
import numpy as np,json
from PIL import Image
nir=np.array(Image.open('../全域资料库/高程与路网/20260505_NIR.tif'))
h=np.fromfile('assets/terrain.bin','f').reshape(nir.shape)
m=np.full(nir.shape,1e3,np.float32);levels=[]
for x,z,name in [(982,638,'海中海'),(996,685,'仙女湖'),(1284,307,'青龙湖'),(1049,383,'七彩湖'),(1158,425,'东坡'),(882,431,'迎风湾'),(986,457,'万里')]:
 L,n=label(nir< (1270 if x==996 else 1160),np.ones((3,3)));cnt=np.bincount(L.ravel());cnt[0]=0
 near=L[z-18:z+18,x-18:x+18];i=near.ravel()[cnt[near].argmax()];mask=L==i
 ys,xs=np.where(mask);y=float(np.median(h[mask]))
 print(name,xs.min(),ys.min(),xs.max(),ys.max(),len(xs),round(y,1))
 d=gaussian_filter((edt(~mask)-edt(mask))*10,.58)
 if x==996:d-=3
 m=np.minimum(d,m)
 levels.append([int(xs.min()*10-60),int(ys.min()*10-60),int(xs.max()*10+60),int(ys.max()*10+60),round(y,2)])
np.clip(m,-100,1000).astype('f').tofile('assets/lakes.bin')
json.dump(levels,open('assets/levels.json','w'))
