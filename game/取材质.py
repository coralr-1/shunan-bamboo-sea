from pathlib import Path
import subprocess as sp,json,concurrent.futures as cf
def material(key):
 s=sp.check_output(['curl','-fsSL','--max-time','29','https://api.polyhaven.com/files/'+key])
 d=json.loads(s)
 Path('/tmp/zh_mat_'+key+'.json').write_bytes(s)
 sky=key.endswith('puresky')
 for t in (['hdri'] if sky else ['Diffuse','nor_gl']):
  try: a=d[t]['2k' if sky else '1k']['hdr' if sky else 'jpg']
  except Exception:print(key,t,'no');continue
  url=a['url'];p=Path('/tmp/'+key+'.hdr') if sky else Path('assets')/(key+'_'+t+'.jpg')
  if not p.exists():
   b=sp.run(['curl','-fsSL','--max-time','55',url,'-o',str(p)])
   if b.returncode:print('failed',key);continue
  print(t,key,p.stat().st_size,flush=True)
if __name__=='__main__':
 keys=['kloofendal_38d_partly_cloudy_puresky','kloofendal_misty_morning_puresky','rough_linen','worn_asphalt','rock_pitted_mossy','rock_face_03','brown_mud_leaves_01','bamboo_wall','grey_roof_tiles','grey_plaster_02','weathered_brown_planks']
 with cf.ThreadPoolExecutor(5) as p:list(p.map(material,keys))
 if not Path('assets/sky.png').exists():
  from imageio_ffmpeg import get_ffmpeg_exe
  sp.run([get_ffmpeg_exe(),'-loglevel','error','-y','-i','/tmp/kloofendal_38d_partly_cloudy_puresky.hdr','-vf','format=gbrpf32le,tonemap=mobius:param=.17:desat=1,format=gbrp,eq=gamma=2.2,format=rgb24','assets/sky.png'],check=True)
