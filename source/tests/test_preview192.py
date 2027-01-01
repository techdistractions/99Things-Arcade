from test_preview188 import b,matches
from pathlib import Path
s=(Path(__file__).resolve().parents[1]/'matchmenu94.h').read_text()
assert [set(b[i][j] for j in set.union(*matches(b[i]))) for i in range(1,4)]==[{3},{1},{0}]
assert '{51,25,13}' in s
assert 't<4700?"4":"3"' in s
assert 'renew=k&&t>=19000' in s
assert 'elapsed[k]%23500' in s
assert 'active&&ha49&&!confirm106' in s
print('PASS: objective identities, move counter, Endless renewal and independent tutorial clock source assertions')
