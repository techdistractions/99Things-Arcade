import re, ast
from pathlib import Path
s=(Path(__file__).resolve().parents[1]/'heritage_ui49.h').read_text()
def array(name):
 t=re.search(name+r'\[\d+\]\[24\]=\{(.*?)\};',s,re.S)[1];return ast.literal_eval('['+t.replace('{','[').replace('}',']')+']')
b=array('demo188');o=array('origin188')
def matches(a):
 h=set();v=set()
 for y in range(4):
  for x in range(4):
   i=y*6+x
   if len(set(a[i:i+3]))==1:h.update(range(i,i+3))
 for y in range(2):
  for x in range(6):
   i=y*6+x
   if a[i]==a[i+6]==a[i+12]:v.update([i,i+6,i+12])
 return h,v
assert matches(b[0])==(set(),set())
a=b[0].copy();a[15],a[16]=a[16],a[15];assert a==b[1]
for k,(mask,vertical) in enumerate([(57344,False),(532608,True),(3670016,False)]):
 h,v=matches(b[k+1]);m={i for i in range(24) if mask>>i&1};assert len(m)==3 and (h,v)==((set(),m) if vertical else (m,set()))
 for x in range(6):
  survivors=[y for y in range(4) if y*6+x not in m];n=4-len(survivors)
  assert [o[k][y*6+x] for y in range(4)]==list(range(-n,0))+survivors
  for y,old in enumerate(survivors,n):assert b[k+2][y*6+x]==b[k+1][old*6+x]
assert matches(b[4])==(set(),set())
print('PASS: stable endpoints, single adjacent swap, horizontal/vertical/horizontal masks, three complete gravity/refill transitions')
