import ctypes as C, numpy as np
from pathlib import Path
L=C.CDLL('libfluidsynth.so.3')
def fn(n,rest,args):
 f=getattr(L,n); f.restype=rest; f.argtypes=args; return f
P=C.c_void_p; I=C.c_int; D=C.c_double
s=fn('new_fluid_settings',P,[])(); fn('fluid_settings_setnum',I,[P,C.c_char_p,D])(s,b'synth.sample-rate',48000)
f=fn('new_fluid_synth',P,[P])(s); sf=fn('fluid_synth_sfload',I,[P,C.c_char_p,I])(f,b'/usr/share/sounds/sf2/TimGM6mb.sf2',1); assert sf>=0
program=fn('fluid_synth_program_select',I,[P,I,I,I,I]); on=fn('fluid_synth_noteon',I,[P,I,I,I]); off=fn('fluid_synth_all_sounds_off',I,[P,I]); write=fn('fluid_synth_write_s16',I,[P,I,P,I,I,P,I,I]); noteoff=fn('fluid_synth_noteoff',I,[P,I,I]);
lines=['/* Sample-based experimental audio; see SAMPLE_LICENSE.txt. */']
for id,patch,notes in [(3,30,[(40,47),(43,50),(45,52)]),(9,56,[(64,),(67,)]),(1,125,[(60,)]),(92,14,[(76,)])]:
 off(f,0); assert program(f,0,sf,0,patch)==0
 chunks=[]
 for ns in notes:
  for n in ns:on(f,0,n,110)
  a=np.zeros((3840 if len(notes)>1 else 11520,2),dtype=np.int16); ptr=a.ctypes.data;write(f,len(a),ptr,0,2,ptr,1,2);chunks.append(a.astype(float).mean(axis=1))
  for n in ns:noteoff(f,0,n)
 x=np.concatenate(chunks); x-=x.mean(); x*=np.minimum(1,np.arange(len(x))/96)*np.minimum(1,np.arange(len(x))[::-1]/480);x=(x*22000/max(1,abs(x).max())).astype(np.int16); assert abs(x).max()>1000
 lines.append('static const int16_t sample%d[]={%s};'%(id,','.join(map(str,x))))
Path('samples32.h').write_text('\n'.join(lines))
