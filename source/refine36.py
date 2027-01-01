import re,csv,numpy as np
from pathlib import Path
from scipy.signal import butter,sosfilt,resample_poly
import soundfile as sf
h=Path('candidates33.h').read_text();a=[[(f,int(n)) for f,n in re.findall(r'\{"([^"]+)",(\d+)\}',r)] for r in h.splitlines()[1:100]];v=[[int(x) for x in re.findall(r'-?\d+',r)] for r in h.split('initialvotes[99][4]={\n')[1].splitlines()[:99]]
for line in Path('/mnt/data/AUDIO_FEEDBACK(3).LOG').read_text().splitlines():
 p=line.split('\t');i=int(p[1]);
 if p[0]=='P035' and p[5]=='UP':
  j=[f for f,n in a[i]].index(p[8]);v[i][j]=1
rng=np.random.default_rng(36);t=np.arange(11520)/48000;w=rng.normal(size=len(t));
def band(lo,hi):return sosfilt(butter(2,[lo,hi],btype='bandpass',fs=48000,output='sos'),w)
low=band(90,650);mid=band(450,2200);high=band(1800,8500)
def e(at,d,attack=.001):
 x=t-at;return np.clip(x/attack,0,1)*np.exp(-np.maximum(x,0)/d)
def tone(at,f,d,slide=0):
 x=np.maximum(t-at,0);return e(at,d)*np.sin(2*np.pi*(f*x+slide*x*x/2))
def ring(at,f,d):return tone(at,f,d)+.28*tone(at,f*2.76,d*.5)+.13*tone(at,f*4.1,d*.3)
def wet():
 y=np.zeros_like(t)
 for at,f in [(0,420),(.028,230),(.057,310),(.09,150),(.135,210)]:y+=e(at,.026,.006)*(mid*.7+low*1.6)+.3*tone(at,f,.022,-f*12)
 return y
# distinct new sound recipes, all independent of rejected PCM
bark=Path('/tmp/a033/P033_AUDIO/sounds/plinkfx/creature/dog-bark-1.wav');x,sr=sf.read(bark);x=x.mean(axis=1) if x.ndim>1 else x;x=resample_poly(x,48000,sr);x=x[np.argmax(abs(x)>max(abs(x))*.08):];x=resample_poly(x,5,3)[:5100];dog=np.zeros_like(t);dog[:len(x)]=x;dog[6000:6000+len(x)]=x*.88
sounds={12:dog,22:(tone(0,330,.17,-850)+.4*tone(0,660,.12,-1700))*np.clip(t/.035,0,1),25:tone(0,650,.09,4500)+.35*tone(0,1300,.045,9000),28:wet(),30:sum(high*e(at,.013)+mid*e(at,.021) for at in [0,.023,.047,.08]),31:ring(0,523,.055)+ring(.075,659,.065)+ring(.14,784,.06),32:ring(0,880,.095),47:mid*e(0,.012)+ring(0,740,.033),48:low*e(0,.04)+sum((mid+high*.7)*e(at,.019) for at in [.035,.047,.061,.08,.11,.14]),50:ring(0,1050,.045)+tone(.045,420,.085,1900),52:sum(e(at,.035)*np.sign(np.sin(2*np.pi*f*t)) for at,f in [(0,440),(.055,660),(.11,880)]),62:wet()*.8+low*e(.08,.07,.02),65:sum(low*e(at,.025)+mid*e(at,.008)+tone(at,190,.022) for at in [0,.115]),72:sum(tone(at,90,.045,-650)+low*e(at,.016) for at in [0,.12])}
for i,y in sounds.items():
 assert not any(z>0 for z in v[i]);y=y*np.clip((.24-t)/.012,0,1);y=(y/max(abs(y))*22000).astype('<i2');f=f'p036_{i:02}.pcm';y.tofile('AUDIO/'+f);a[i]=[(f,len(y))];v[i]=[0]*4
Path('candidates33.h').write_text('static const struct {const char *file; int n;} candidates[99][4]={\n'+''.join('{'+','.join('{"%s",%d}'%x for x in r)+'},\n' for r in a)+'};\nstatic const int counts[99]={'+','.join(str(len(r)) for r in a)+'};\nstatic const int initialvotes[99][4]={\n'+''.join('{'+','.join(map(str,r[:4]))+'},\n' for r in v)+'};\n')
used={f for r in a for f,n in r};
for p in Path('AUDIO').glob('*.pcm'):
 if p.name not in used:p.unlink()
for r in a:
 for f,n in r:
  if n:assert Path('AUDIO/'+f).stat().st_size==n*2
p=Path('AUDIO_MANIFEST.csv');rr=list(csv.DictReader(p.open()));fields=list(rr[0]);rr=[r for r in rr if r['pcm'] in [f for f,n in a[int(r['id'])]]];
for r in rr:
 i=int(r['id']);j=[f for f,n in a[i]].index(r['pcm']);r['candidate']=j+1;r['approved']=v[i][j]
with p.open('w') as f:wr=csv.DictWriter(f,fields);wr.writeheader();wr.writerows(rr)
print('approved',sum(any(z>0 for z in r) for r in v),'pending',[i for i,r in enumerate(v) if not any(z>0 for z in r)])
