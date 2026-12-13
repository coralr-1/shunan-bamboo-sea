import numpy as np
from scipy.signal import butter,sosfilt
from scipy.io.wavfile import write
S=32000
rng=np.random.default_rng(116)
def noise(n,lo,hi):
 a=sosfilt(butter(3,[lo,hi],fs=S,btype='bandpass',output='sos'),rng.normal(size=n))
 return a/a.std()
def out(name,y):
 y=np.clip(y,-.95,.95)
 write('assets/'+name+'.wav',S,np.int16(y*32767))
t=np.arange(S*18)/S
T=np.pi*2
for i,name in enumerate(['forest','water','mount','brook']):
 y=np.zeros((len(t),2))
 for k in range(2):
  w=.55+.19*np.sin(T*t*3/18+k*.46)+.11*np.sin(T*t*7/18+k*.8)
  y[:,k]=w*(noise(len(t),180,700)*.021+noise(len(t),1600,5600)*.007)+.013*noise(len(t),65,166)
  if i%2:y[:,k]+=noise(len(t),650,9200)*(.005+.009*w)*(1.75 if i==3 else 1)
  if i==1:y[:,k]+=noise(len(t),269,1382)*np.maximum(0,np.cos(T*.444444*t+.3*k))**4*.027
 def add(p,signal,pan):
  a=int(S*p);b=min(len(t),a+len(signal))
  y[a:b]+=signal[:b-a,None]*np.array([pan,1-pan])
 if i%2:
  for j in range(480 if i==3 else 140):
   h=np.arange(S//10)/S;f=rng.uniform(360,1680)
   add(rng.uniform(.1,17.96),.029*np.sin(T*f*h*(1+2.55*h))*np.exp(-h*88),rng.uniform(.1,.85))
 for j in range([6,3,3,5][i]):
  p=rng.uniform(.19,16.3);base=rng.uniform(1650,3020);pan=rng.uniform(.1,.92)
  for n in range(rng.integers(2,5)):
   h=np.linspace(0,1,int(S*rng.uniform(.085,.245)))
   osc=np.sin(T*np.cumsum(base*(1+.11*n+.27*np.sin(h*3.94+n*.5)+.045*np.sin(h*18)))/S)
   a=.043*osc*np.sin(h*np.pi)**2
   add(p,a,pan);add(p+.106,a*.22,1-pan);p+=len(h)/S+.042
 # quiet pentatonic harmonics
 for j,m in enumerate([50,57,62,64,69,66,57,64,59,62,69,74,71,69,66,62]):
  f=440*2**((m-69)/12);h=np.arange(S*4)/S
  A=sum(np.sin(T*h*f*k*(1+.00007*k*k))*np.exp(-h*k*.82)/k**1.49 for k in (1,2,3,4))
  a=.045*A*np.minimum(1,h*120)
  p=[0,.18,.52,1.76,2.1,3.54,4.6,5.25,8,8.29,9.12,10.43,11.86,12.77,13.55,14.18][j]
  add(.25+p,a,.33+j%2*.34);add(.56+p,.24*a,.5)
 y[:800]*=np.linspace(0,1,800)[:,None];y[-2400:]*=np.linspace(1,0,2400)[:,None]
 out(name,y)
t=np.arange(int(S*.23))/S
out('step',(.14*noise(len(t),81,256)+.031*noise(len(t),910,5700))*np.exp(-30*t)*np.minimum(1,t*186))
t=np.arange(S*2)/S
out('chime',sum(.135*np.sin(T*f*np.maximum(0,t-i*.123))*np.exp(-np.maximum(0,t-i*.123)*3) for i,f in enumerate([659.26,880,1174.66])))
