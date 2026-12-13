"""Outer viewshed, sampled from the adjacent 1 arcsecond Skadi tiles."""
from pathlib import Path
import numpy as np,gzip
from scipy.ndimage import map_coordinates
source=Path('../全域资料库/高程与路网')
def load(lon):
 return np.frombuffer(gzip.decompress((source/f'N28E{lon}.hgt.gz').read_bytes()),'>i2').reshape(3601,3601)
dem=np.hstack([load(104)[:,:-1],load(105)])
z,x=np.mgrid[-16000:26401:64,-16000:32001:64]
grid=map_coordinates(dem.astype(np.float32),[(29-28.526+z*.094/10400)*3600,(.923+x*.162/15900)*3600],order=1)
assert grid.min()>0 and grid.shape==(663,751)
print('outer range',grid.min(),grid.max())
grid.astype('<f4').tofile('assets/mountains.bin')
