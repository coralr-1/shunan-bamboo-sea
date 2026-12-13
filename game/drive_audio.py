"""Use the recorded speed and footsteps to synchronise the game's dry sound assets."""
import sys,pathlib,subprocess
import numpy as np
from scipy.io.wavfile import read,write
from imageio_ffmpeg import get_ffmpeg_exe,count_frames_and_secs
root=pathlib.Path(sys.argv[1])
N,duration=count_frames_and_secs(str(root/'video.mp4'))
assert N==720
a=np.loadtxt(root/'drive')
assert len(a)==N
S=32000
def sound(name):
 rate,data=read('assets/'+name+'.wav');assert rate==S
 return data.astype(float)/32768.
t=np.arange(round(S*duration))/S
speed=np.interp(t*30,a[:,0],np.abs(a[:,2]))
engine=sound('engine')
rpm=.8+np.minimum(.98,speed*.053)
gain=np.interp(t,[0,86/30,3.35,20.72,21.07,24],[0,0,1,1,0,0])
mix=np.resize(sound('forest'),len(t))*(.84-.38*gain)
mix+=np.interp(np.cumsum(rpm)%len(engine),np.arange(len(engine)),engine)*gain*(.112+np.minimum(.21,speed*.012))
foot=sound('step')
for k in np.flatnonzero(a[:,3]):
 j=round(k*S/30);m=min(len(t)-j,len(foot))
 mix[j:j+m]+=foot[:m]*.47
mix*=np.clip(t/.2,0,1)*np.clip((duration-t)/.55,0,1)
write(root/'mix.wav',S,(np.clip(mix*min(2.6,.89/np.max(abs(mix))),-.96,.96)*32767).astype('int16'))
subprocess.run([get_ffmpeg_exe(),'-hide_banner','-loglevel','error','-y','-i',str(root/'video.mp4'),'-i',str(root/'mix.wav'),'-vf','scale=1920:1080:flags=lanczos','-c:v','libx264','-preset','fast','-crf','15','-pix_fmt','yuv420p','-c:a','aac','-b:a','160k','-movflags','+faststart','-shortest',sys.argv[2]],check=True)
