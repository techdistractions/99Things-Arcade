# P196 verification
- Host GCC: 6000 manual shuffles, 150 final-turn puzzles and dead-board recovery passed. Manual and automatic phase 6 remains active until 3000 ms; legal board, no existing matches, unchanged goals/score/statistics verified for manual shuffle.
- Windows x64 LLVM-MinGW compiled main.c and match.c and linked with unchanged P195 objects successfully.
- Native visual/input, grayscale readback performance, audio suitability, checkpoint and record persistence remain pending. The animation uses visual permutations of the final generated board, not physical tile tracking; no intermediate state enters the engine. Existing UI sound reused. Save error text retained, no persistent ready message. No new save format.
