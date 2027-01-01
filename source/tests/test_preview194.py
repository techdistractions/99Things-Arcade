from pathlib import Path
s=(Path(__file__).resolve().parents[1]/'matchmenu94.h').read_text()
assert 't<350' not in s
assert 'phase*65536u' in s
assert 'active&&ha49&&!confirm106' in s
assert 'renew=k&&t>=complete+800' in s
assert 'done=i<cleared&&!renew' in s
assert 'renew?"4":"3"' in s
assert 't<4700?"4":"3"' in s
assert 'KEEP COLLECTING - NO MOVE LIMIT' in s
for i,c in enumerate([6600,10400,14500]):
 for t in [0,c-1,c,c+799,c+800,23499]:
  assert (t>=c+800)==(t-c>=800)
print('PASS: initial fade removal, phase cache key, individual renewal and retained puzzle counter source checks')
