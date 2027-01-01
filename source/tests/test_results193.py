from pathlib import Path
s=Path('main.c').read_text(); h=Path('matchresults193.h').read_text(); c=Path('sandbox92.h').read_text()
assert 'if(m.done)resultdraw193();else match_render127' in s
assert 'if(m.done){resultaction193(a);return;}' in s
assert 'if(m.done){resultclick193(x,y);return;}' in s
assert 'mid94' not in h and 'last136' not in h
assert 'if(i>=4&&!vals[i])continue;' in h
assert 'if(custommatch94&&checkpoint_error142)return;' in h
assert 'resultreset193();matchbegun=SDL_GetTicks()-c.elapsed;' in c
assert 'MoveFileExA' in h and 'if(best&&ms>=best)return;' in h
assert 'm.stats.multi_run_turns' in h and 'm.stats.cleared' in h
print('PASS: results routing, actual counters, hidden IDs, checkpoint guard and best-write source assertions')
