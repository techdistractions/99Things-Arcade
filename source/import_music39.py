import zipfile, pathlib, subprocess, csv
out=pathlib.Path('/tmp/p039/MUSIC'); rows=[]
for pack,fn in [('SHEETWISE','Soft-Rooms-BGM-Loops-OGG.zip'),('ABSTRACTION','music-loop-bundle-2025-q4.zip')]:
 with zipfile.ZipFile('/mnt/data/'+fn) as z:
  for name in z.namelist():
   if name.lower().endswith('.txt'): (out/(pack+'_'+pathlib.Path(name).name)).write_bytes(z.read(name))
   if not name.lower().endswith('.ogg'): continue
   i=len(rows); p=out/f'{i:02}.pcm'; subprocess.run(['ffmpeg','-v','error','-y','-i','pipe:0','-f','s16le','-ar','22050','-ac','2',str(p)],input=z.read(name),check=True); rows.append((i,pathlib.Path(name).stem,pack,p.stat().st_size//4))
with open(out/'MANIFEST.csv','w') as f: csv.writer(f).writerows([('id','title','artist','frames_22050_stereo')]+rows)
with open('/tmp/p039/music39tracks.h','w') as f:
 f.write('static const char *mtitles[]={'+','.join('"'+r[1].upper().replace('_',' ')+'"' for r in rows)+'};\nstatic const char *martists[]={'+','.join('"'+r[2]+'"' for r in rows)+'};\n#define MN '+str(len(rows))+'\n')
print(len(rows))
