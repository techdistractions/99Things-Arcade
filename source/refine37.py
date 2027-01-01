import re,sys,csv,hashlib
from pathlib import Path
import numpy as np
from scipy.signal import butter,sosfilt
h=Path('candidates33.h').read_text();a=[[(f,int(n)) for f,n in re.findall(r'\{"([^"]+)",(\d+)\}',r)] for r in h.splitlines()[1:100]];v=[[int(x) for x in re.findall(r'-?\d+',r)] for r in h.split('initialvotes[99][4]={\n')[1].splitlines()[:99]]
for line in Path(sys.argv[1]).read_text().splitlines():
 p=line.split('\t');i=int(p[1]);
 if p[0]=='P036' and p[5]=='UP':v[i][[f for f,n in a[i]].index(p[8])]=1
rng=np.random.default_rng(37);t=np.arange(21600)/48000;noise=rng.normal(size=len(t))
def band(lo,hi):return sosfilt(butter(2,[lo,hi],btype='bandpass',fs=48000,output='sos'),noise)
def pulse(at,dur,attack,release):
 x=t-at;return np.clip(x/attack,0,1)*np.clip((dur-x)/release,0,1)
def bark(at,f):
 x=np.maximum(t-at,0);ph=2*np.pi*(f*x-100*x*x+0.4*np.sin(2*np.pi*21*x)/(2*np.pi)); glottal=sum(np.sin(k*ph)/k**.85 for k in range(1,13)); glottal=sosfilt(butter(2,[90,1400],btype='bandpass',fs=48000,output='sos'),glottal);return pulse(at,.175,.009,.065)*(.85*glottal+.65*band(180,850)+.14*band(850,2200))
def whale(at,f,dur):
 x=np.clip((t-at)/dur,0,1);hz=f+105*np.sin(np.pi*x)-65*x+5*np.sin(2*np.pi*3*x);ph=2*np.pi*np.cumsum(hz)/48000;return pulse(at,dur,.045,.065)*(np.sin(ph)+.42*np.sin(2*ph)+.18*np.sin(3*ph))
for i,y in {12:bark(.008,112)+.9*bark(.225,98),22:whale(0,215,.225)+.8*whale(.23,180,.22)}.items():
 if i==22:y[1100:]+=.13*y[:-1100].copy()
 y*=np.clip((.45-t)/.015,0,1);f=f'p037_{i:02}.pcm';(y/max(abs(y))*22000).astype('<i2').tofile('AUDIO/'+f);a[i]=[(f,len(y))];v[i]=[0]*4
Path('candidates33.h').write_text('static const struct {const char *file; int n;} candidates[99][4]={\n'+''.join('{'+','.join('{"%s",%d}'%x for x in r)+'},\n' for r in a)+'};\nstatic const int counts[99]={'+','.join(str(len(r)) for r in a)+'};\nstatic const int initialvotes[99][4]={\n'+''.join('{'+','.join(map(str,r[:4]))+'},\n' for r in v)+'};\n')
used={f for r in a for f,n in r};
for p in Path('AUDIO').glob('*.pcm'):
 if p.name not in used:p.unlink()
for r in a:
 for f,n in r:
  if n:assert Path('AUDIO/'+f).stat().st_size==n*2
print('approved',sum(any(z>0 for z in r) for r in v),'pending',[i for i,r in enumerate(v) if not any(z>0 for z in r)])
