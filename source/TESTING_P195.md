# P195 verification
- Windows x64 main and match compilation and executable link with unchanged P194 support objects: passed.
- tests/test_p195.c: 6000 manual shuffles, 150 final-turn puzzles, synthetic dead-board failure/recovery: passed.
- test_match.c: 10000 generic turns passed.
- Native UI, persistence, historical replay and human calibration pending. No checkpoint format changes. Automatic dead-board fill is immediate; manual shuffle animates. Board population can change during shuffle.
