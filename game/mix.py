import sys,pathlib,subprocess,os
import numpy as np
from scipy.io.wavfile import read,write
from imageio_ffmpeg import get_ffmpeg_exe
path=pathlib.Path(sys.argv[1])
from imageio_ffmpeg import count_frames_and_secs
N,duration=count_frames_and_secs(str(path/'video.mp4'))
print('Frames',N,'duration',duration)
S=32000
secs=int(duration+1)
def snd(n):
 s,w=read('assets/'+n+'.wav');assert s==S
 return w.astype(float)/32768.
def loop(n):return np.resize(snd(n),S*secs)
t=np.arange(S*secs)/S
steps=np.loadtxt(path/'steps')
swap=np.clip((t-steps[-1]/30)/2.45,0,1)
a=loop('forest')*(1-swap)*.86+loop('mount')*swap*.72
step=snd('step')
for k,x in enumerate(steps):
 j=int(x*S/30);a[j:j+len(step)]+=step*(.39+.074*np.sin(k*2))
a*=np.clip(t/.23,0,1)*np.clip((duration-t)/.91,0,1)
write(path/'mix.wav',S,(np.clip(a*min(2.4,.85/np.max(abs(a))),-.96,.96)*32767).astype('int16'))
subprocess.run([get_ffmpeg_exe(),'-hide_banner','-loglevel','error','-y','-i',str(path/'video.mp4'),'-i',str(path/'mix.wav'),'-vf',('scale=1920:1080:flags=lanczos' if os.getenv('DECK') else 'scale=1080:1920:flags=lanczos'),'-c:v','libx264','-preset','fast','-crf','15','-pix_fmt','yuv420p','-c:a','aac','-b:a','160k','-movflags','+faststart','-shortest',sys.argv[2]],check=True)
