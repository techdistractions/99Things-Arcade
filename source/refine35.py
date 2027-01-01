import re,csv,numpy as np
from pathlib import Path
from scipy.signal import resample_poly, butter,sosfilt
h=Path('candidates33.h').read_text(); rows=h.splitlines()[1:100]; votes=h.split('initialvotes[99][4]={\n')[1].splitlines()[:99]; a=[[(f,int(n)) for f,n in re.findall(r'\{"([^"]+)",(\d+)\}',r)] for r in rows]; v=[[int(x) for x in re.findall(r'-?\d+',r)] for r in votes]; v=[x+[0]*(4-len(x)) for x in v]; old=[list(x) for x in a]; bad={12:'032.pcm',28:'061.pcm',93:'182.pcm',96:'188.pcm'}
for i,f in bad.items():
 j=[x[0] for x in a[i]].index(f); a[i].pop(j);v[i].pop(j)
j=[x[0] for x in a[19]].index('050.pcm');a[19].insert(0,a[19].pop(j));v[19]=[1,0,0,0]
rng=np.random.default_rng(35); t=np.arange(11520)/48000; w=rng.normal(size=len(t)); low=sosfilt(butter(2,650,fs=48000,output='sos'),w); high=sosfilt(butter(2,1800,fs=48000,btype='high',output='sos'),w)
def env(at,d):
 x=t-at;return np.where(x>=0,np.minimum(1,np.maximum(x,0)/.002)*np.exp(-np.maximum(x,0)/d),0)
def ring(at,f,d):
 x=t-at;return env(at,d)*(np.sin(2*np.pi*f*x)+.32*np.sin(2*np.pi*f*2.71*x)+.13*np.sin(2*np.pi*f*4.16*x))
def sample(f):return np.fromfile('AUDIO/'+f,dtype='<i2').astype(float)/22000
new=[]
for i in range(99):
 if any(x>0 for x in v[i]):continue
 if i==12:
  x=resample_poly(sample('030.pcm'),4,3); x=x[:4800]; y=np.zeros(len(t)); y[:len(x)]=x;y[5760:5760+len(x)]=x*.85; desc='Lower pitched double bark from 030.pcm'
 elif i==28: y=low*(env(0,.055)+env(.075,.045))*4+np.sin(2*np.pi*(120*t-160*t*t))*env(.025,.045)*.5;desc='Wet squish gesture'
 elif i==93: y=(high*.3+np.sin(2*np.pi*2200*t))*env(0,.004)+(high*.25+np.sin(2*np.pi*1100*t))*env(.12,.008);desc='Mechanical tick tock'
 elif i==96:y=ring(0,230,.075)+.3*ring(0,410,.035);desc='Resonant metal bong'
 elif i==29:y=high*(env(0,.009)+env(.027,.012)+env(.062,.008))*1.4+low*env(0,.025);desc='Crisp vegetable crunch'
 else:
  # use existing identity-specific procedural implementation for missing identities; generated below by C
  a[i]=[('refined',0)]+a[i][:3];v[i]=[0]*4;new.append((i,'Identity-specific procedural trial'));continue
 y*=np.minimum(1,(.24-t)/.012).clip(0,1); y=y/max(abs(y))*22000;f=f'new{i:02}.pcm';y.astype('<i2').tofile('AUDIO/'+f);a[i]=[(f,len(y))]+a[i][:3];v[i]=[0]*4;new.append((i,desc))
# remove old alternatives for explicitly rejected objects, avoid cycling through same poor family
for i in bad:a[i]=a[i][:1];v[i]=[0]*4
out='static const struct {const char *file; int n;} candidates[99][4]={\n'+''.join('{'+(','.join('{"%s",%d}'%x for x in r) or '{0,0}')+'},\n' for r in a)+'};\nstatic const int counts[99]={'+','.join(str(len(r)) for r in a)+'};\nstatic const int initialvotes[99][4]={\n'+''.join('{'+','.join(map(str,r[:4]))+'},\n' for r in v)+'};\n';Path('candidates33.h').write_text(out)
used={f for r in a for f,n in r};
for p in Path('AUDIO').glob('*.pcm'):
 if p.name not in used:p.unlink()
p=Path('AUDIO_MANIFEST.csv'); rr=list(csv.DictReader(p.open())); fields=list(rr[0]); rr=[r for r in rr if any(f==r['pcm'] for f,n in a[int(r['id'])])];
for r in rr:
 i=int(r['id']);j=[f for f,n in a[i]].index(r['pcm']);r['candidate']=j+1;r['approved']=v[i][j]
with p.open('w') as f:wr=csv.DictWriter(f,fields);wr.writeheader();wr.writerows(rr)
with open('P035_TRIALS.csv','w') as f:wr=csv.writer(f);wr.writerow(['id','description']);wr.writerows(new)
print('approved',sum(any(x>0 for x in r) for r in v),'trials',len(new),'assignments',sum(map(len,a)))
