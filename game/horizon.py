"""Sky visibility and three sun horizons built from the same Skadi terrain as the game."""
import numpy as np
from scipy.ndimage import gaussian_filter
for name,step,shape in [('terrain',10,(1040,1590)),('mountains',64,(663,751))]:
 a=np.fromfile('assets/'+name+'.bin','<f4').reshape(shape)
 # At each DEM point, take the largest occluding slope in each compass direction.
 def horizon(x,z):
  n=np.hypot(x,z);slope=np.zeros_like(a)
  for s in [1,2,3,5,7,10,14,19,25,33,45,64,90,128,175]:
   i,j=round(z*s/n),round(x*s/n)
   h=np.roll(a,(-i,-j),(0,1))
   if i>0:h[-i:]=0
   if i<0:h[:-i]=0
   if j>0:h[:,-j:]=0
   if j<0:h[:,:-j]=0
   slope=np.maximum(slope,(h-a)/(np.hypot(i,j)*step))
  return gaussian_filter(slope,.64)
 sky=sum(np.arctan(horizon(np.cos(t),np.sin(t))) for t in np.arange(8)*np.pi/4)/8
 lights=[]
 for x,y,z in [(33,58,-71),(-61,31,-68),(49,89,41)]:
  lights.append(np.clip((y/np.hypot(x,z)-horizon(x,z))/.27+.5,0,1))
 out=np.stack([np.clip(1.-sky*1.35,0,1)]+lights,2)
 print(name,out.mean((0,1)))
 (out*255+.5).astype('u1').tofile('assets/'+name+'Light.bin')
