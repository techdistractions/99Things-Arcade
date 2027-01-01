import csv, pathlib, hashlib, subprocess, numpy as np, shutil
root=pathlib.Path('/tmp/a033/P033_AUDIO'); out=pathlib.Path('/tmp/p033'); (out/'AUDIO').mkdir(exist_ok=True)
ids={r['Artwork']:int(r['ID']) for r in csv.DictReader(open(out/'CATEGORY_AUDIT.csv'))}; rows=list(csv.DictReader(open(root/'P033_CANDIDATES.csv',encoding='utf-8-sig'))); groups=[[] for _ in range(99)]; manifest=[]; cache={}
for r in rows:
 p=root/r['path']; assert hashlib.sha256(p.read_bytes()).hexdigest()==r['sha256'],p
 if r['path'] not in cache:
  a=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',str(p),'-t','20','-ac','1','-ar','48000','-f','f32le','-']),dtype='<f4').copy(); assert len(a) and np.max(abs(a))>0
  # first significant onset, with 5ms lead; preserve short signature
  peak=np.max(abs(a)); ix=np.flatnonzero(abs(a)>peak*.035); start=max(0,int(ix[0])-240); a=a[start:start+11520]; a*=.68/max(np.max(abs(a)),.0001); n=min(96,len(a)//3); a[:n]*=np.linspace(0,1,n); n=min(720,len(a)//3); a[-n:]*=np.linspace(1,0,n); name=f'{len(cache):03}.pcm'; (out/'AUDIO'/name).write_bytes((a*32767).astype('<i2').tobytes()); cache[r['path']]=(name,len(a))
 name,n=cache[r['path']]; i=ids[r['object']]; groups[i].append((name,n)); manifest.append(dict(r,id=i,pcm=name,samples=n))
with open(out/'AUDIO_MANIFEST.csv','w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=manifest[0]);w.writeheader();w.writerows(manifest)
with open(out/'candidates33.h','w') as f:
 f.write('static const struct {const char *file; int n;} candidates[99][%d]={\n'%max(map(len,groups)))
 for g in groups:f.write('{'+','.join('{"'+p+'",'+str(n)+'}' for p,n in g)+'},\n' if g else '{{0,0}},\n')
 f.write('};\nstatic const int counts[99]={'+','.join(str(len(g)) for g in groups)+'};\n')
for p in ['LICENSE','README.md']:shutil.copy(root/p,out/('LIBRARY_'+p))
print(len(rows),len(cache),sum(bool(g) for g in groups),max(map(len,groups)))
