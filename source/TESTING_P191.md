# P191 verification
- Windows x64 main.c and match.c compiled and linked against unchanged P190 supporting objects.
- `cc -O3 tests/test_p191.c match.c -o test191 && ./test191`: 24 seeds per difficulty, 2 versions, 3 policies = 720 games; 120 additional deterministic witness completions. Seed 0F8DD5F2 included. Random legal, match-size plus modest objective weighting, and strong objective weighting are proxy policies, not human skill models. See P191_SIM.log. Sampled feasibility is not a universal guarantee.
- `cc -O2 test_puzzle.c match.c -o test_puzzle && ./test_puzzle`: 200 deterministic legacy puzzles passed.
- `cc -O2 test_match.c match.c -o test_match && ./test_match`: 10000 turns passed.
- `python tests/test_preview188.py` and `python tests/test_preview190.py`: passed.
- Legacy match_puzzle function unchanged; new M2 IDs route separately. Native replay, checkpoint and visual/input tests pending. Reference seed legacy budget 49, M2 budget 40; screenshot remaining moves not reproduced (no recorded move sequence).
- INSANE proxy completion 10/24, 10/24, 12/24; requires wider sampling and native tuning. Candidate search capped at four; no universal minimum opportunity guarantee. No claim of optimal solution.
