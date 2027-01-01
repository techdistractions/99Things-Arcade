from pathlib import Path
import re
s=(Path(__file__).resolve().parents[1]/'heritage_ui49.h').read_text()
f=s.split('static void matchfocus60(void){',1)[1].split('static void scatterfocus60',1)[0]
assert '%16600' in f
ends=list(map(int,re.findall(r'if\(t<(\d+)\)\{',f)))
assert ends==[2200,4100,6000,7900,10100,12000,13900]
starts=[0]+ends[:-1]
motions=[(1500,700),(3400,700),(4900,1100),(7200,700),(8700,1400),(11300,700),(12800,1100)]
for start,end,(motion,duration) in zip(starts,ends,motions):
 assert motion+duration==end
 assert motion-start in (800,1200,1500)
 assert f'(t-{motion})/{duration}.f' in f
assert 16100-13900==2200
assert 't>16100' in f and '(t-16100)/500.f' in f
print('PASS: seven reading holds, unchanged motion durations, 2200 ms final hold before fade')
