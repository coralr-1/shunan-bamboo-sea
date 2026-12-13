"""Loopable low mechanical hum and road noise, synthesised locally."""
import numpy as np
from scipy.io.wavfile import write
from scipy.ndimage import gaussian_filter1d
t=np.arange(32000*5)/32000
r=np.random.default_rng(632)
grain=gaussian_filter1d(r.standard_normal(len(t)),19,mode='wrap')
phase=np.pi*2*46*t+.056*np.sin(2*np.pi*1.6*t)
x=(.285*np.sin(phase)+.187*np.sin(2*phase+.86)+.099*np.sin(3*phase)+.043*np.sin(5*phase+.3))*(.94+.08*np.sin(phase*.1))+.29*grain+.027*np.sin(phase*7)
write('assets/engine.wav',32000,(x*32760).astype('int16'))
