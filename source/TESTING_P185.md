# P185 verification
- Windows x64 LLVM-MinGW compile and link: passed.
- test_falling185.c: host assertions passed for sizes 40–80, both playfield geometries, bottom and top boundaries, horizontal clipping, empty slots, reverse-order overlapping hits and found-object pass-through. Geometry helpers extracted verbatim from main.c.
- Existing full-exit penalty inspected in source; not independently simulated in this test.
- Native gameplay, touch and animated artwork edge cases pending. No change to P184 calibration or F6 ID format.
