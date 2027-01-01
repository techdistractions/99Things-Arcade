# Current TODO — P181

## Single-player release priorities

- [ ] Native Falling Things balance and UX: target distribution, density transitions at levels 5/9, EASY danger assistance cutoff, preview and Coverflow, pause, HUD, touch hitboxes and neon warning effects.
- [ ] Validate smooth scrolling at 480p/720p/1080p and 30/60/120 Hz; audit fullscreen, resizing, high DPI, handheld and all-mode adaptive layout/input.
- [ ] Qualify native save/resume, replacement, completion, interrupted writes, corrupt backup recovery and legacy record migration across modes; execute Windows save fixture.
- [ ] Qualify historical F2/F3 IDs and timed replay across compilers; generation changed in newer builds. Recover missing legacy93 reference object.
- [ ] Review Match move balance, Scatter statistics and checkpoints, Trophy Room totals, awards, artwork fidelity and remaining menu polish.
- [ ] Complete native all-mode regression and release packaging before stable R001.

Multiplayer and new modes are outside current scope. Preserve existing records, assets and single-player behaviour.

## P182
- Implemented irregular seeded scrolling scatter, variable sizes, shared texture, unified level curve, safe target choice and simplified HUD.
- Pending native Windows playtest: density and spacing feel, target replenishment timing, fade on all artwork packs, music/pause hitboxes, resize, level transitions 4/5 and 9/10, old F2/F3 replay and record migration. Existing pending tests remain open.
- F4 IDs identify new generator; old F2/F3 retain historical grid path. Historical and new records share existing starting-category tables; separate ranking qualification pending.

## P183
- Implemented visible-slot recycling after EASY fade, safe-field gap replenishment with fade-in, population 45/60/75 at levels 0/5/10 (cap 90), tighter spacing and faster continuous speed curve. TOUGH found opacity 100%; TRICKY 40%.
- F5 IDs for changed generator; F4 historical path retained. Native replay qualification for all versions remains pending.
- Pending: native gameplay balance, visual density and clustering, fade-in across artwork packs, target availability under rapid input, level transitions, HUD and all previous open tests. Host simulation resets energy to isolate population; it is not full gameplay qualification.

## P184
- Implemented F6 scatter population targets 55/75/100, gap-aware placement, bounded minor Tough overlap, found opacity 0/30/45%, full onscreen count and spare slots.
- Pending native gameplay, overlap selection and fade appearance; verify sustained Tricky density (host minimum 69 versus target 75), Easy minimum 54 versus 55, historical replay and all prior pending tests. No prior pending tests closed.

## P185 — Falling selection boundaries
- Implemented clipped partial-object hit-testing, including danger-zone bottom edge; existing full-exit penalty retained.
- Host geometry and reverse-order overlap assertions passed; Windows x64 compile/link passed.
- Pending: native mouse/touch partial-target collection, overlap and EASY shake visual edge cases; historical replay qualification and all prior pending tests remain open.

## P186 Match menu
- Implemented header, difficulty-first layout, two mode cards and contextual Endless resume/new/cancel with replacement confirmation.
- Standard Single Puzzle has no checkpoint; starts directly. Custom checkpoints remain separate.
- Removed Match menu replay entry; Custom clipboard replay accepts legacy M IDs with confirmation for Endless replacement.
- Pending native mouse/touch/keyboard/controller visual and save replacement tests; prior pending tests remain open.

## P187
- Implemented independent 6x4 Coverflow tutorial, vertical and horizontal swaps, collection and cascade; menu description updated.
- Pending native visual verification: timing, legibility, loop fade, inactive greyscale and animation-disabled presentation. Existing checkpoint and input qualification remains pending.

## P188
- Implemented single-swap tutorial with horizontal, vertical and final horizontal cascade; host board/gravity regression passed.
- Pending native visual review of all three clearing/refill animations, loop timing and inactive greyscale transition. Existing gameplay/checkpoint qualification remains pending where previously recorded.

## P189
- Match Coverflow captions now share the tutorial stage clock and appear below the card. Board centred in preview; all four selection edges restored.
- Pending native visual review of captions, border and timing. P188 gameplay and cascade arrays unchanged.

## P190
- Implemented tutorial reading holds; motion durations and board arrangements unchanged.
- Pending: native review of caption readability and transition pacing, including inactive card transitions.

## P191 — Match puzzle calibration
- Implemented versioned M2 standard puzzle generation, opportunity-ranked candidate boards and 85/35/25/15/10% witness move margins. Legacy M IDs retain original generation.
- Exposed fifth difficulty and extended existing Endless checkpoint validator without changing layout.
- Host: 720 comparative games, 120 deterministic witness completions, 200 legacy deterministic puzzles, 10,000 Match turns; preview regressions passed. Windows x64 compiled/linked. Native balance, ID replay, checkpoint and input tests pending; expand seed sampling and inspect INSANE completion rates before final signoff.
- P192 approved: independent extended Single Puzzle and Endless animated tutorials explaining objectives, move limit vs replenishing objectives, readable holds, existing greyscale transitions.
- P193 approved: full-screen illustrated completion results, Fluent statistic icons, animated objective rings, count-up stats, personal bests and actual Trophy Room achievements. Hide visible Game IDs; omit zero-value special achievements; use actual committed statistics. Play Again / Mode Select / Main Menu.

## P192
- Implemented independent 23.5-second mode tutorials using verified P188 cascade, objective counters, one-move decrement and Endless objective renewal. Existing selection and checkpoint routing unchanged.
- Native visual review of card layout, caption readability, transitions and input pending. Demonstration uses illustrative small objectives, not actual puzzle budgets.
- P193 approved full-screen illustrated results remains next; retain all P191 qualification outstanding items.

## P193 results milestone
- Implemented full-screen Match results, illustrated actual counters, objective rings, count-up, standard puzzle personal-best time, existing custom Experimenter award and three navigation actions.
- Pending native verification: 480p/720p layout, controller/mouse/touch navigation, custom checkpoint retry and fresh replay, best persistence and achievement display. No historical best backfill or new Trophy Room award thresholds. Preserve P191 calibration and P192 tutorials.

## P194
- Fixed initial blank inactive preview by removing initial fade and keying greyscale cache by tutorial phase. Endless replaces each completed objective individually. Windows compile/link and source regressions passed; native startup and repeated switching remain pending. See TESTING_P194.md.

## P195
- Implemented standard Match difficulty selection EASY/NORMAL/TOUGH (legacy indices retained), terminal dead-board and budget failure, success-only custom result writes, Endless manual shuffle and automatic dead-board recovery.
- Host: 6000 manual shuffles, 150 final-turn puzzles, synthetic dead-board failure/recovery, 10000 generic turns passed. Windows cross-compile/link passed.
- Pending native HUD, touch/controller shuffle, checkpoint persistence, failed-record absence, and historical replay qualification. Automatic recovery is immediate; manual shuffle animates. Shuffle regenerates board using existing weighted fill rather than preserving tile counts.

## P196
- Implemented 3000 ms manual/automatic Endless shuffle, visual shake, permutation, settling and grayscale restoration; simplified HUD and game statistics panel.
- Host shuffle/final-turn tests and Windows cross-link passed.
- Pending native rendering at 480p/720p, grayscale performance, mouse/touch/controller controls, shuffle sound, pause/resume and checkpoint persistence; retain earlier outstanding qualification.

## P197 HUD feedback
- Implemented labelled STATS control, per-objective Arcade palette accents, matching progress rings, low-move warnings and hidden cursor during shuffle. Corrected build identity to P197.
- Pending native visual/input review, including alternate palettes, stats button readability and P196 shuffle appearance/performance. Retain all previous outstanding tests.

## P198
- Implemented Single Puzzle countdown ring with original-budget fraction, 300 ms depletion/colour interpolation, green/yellow/orange/red thresholds and critical pulse.
- Pending: native 480p/720p layout, pause/resume and restored checkpoint appearance; retain prior outstanding qualification.

## P199
- Implemented versioned full-line credit for new standard Match games (M3); physical cleared statistics remain unique. M/M2 and custom IDs retain legacy rules. Checkpoint readers accept pre-P199 layout; new saves carry scoring version.
- Host: 18 intersection fixtures, 200 legacy initial-state comparisons, 6000 shuffle and 150 final-turn cases passed. 72 objective-aware seeded games: EASY 24/24, NORMAL 23/24, TOUGH 8/24. Tough calibration requires further review; not a proof of unsolvability.
- Pending: native checkpoint migration, replay, result persistence, visual feedback, custom scoring version design, dedicated T/cross and multi-cascade objective replacement fixtures, broader solver qualification.

## P200
- Implemented simplified results and same-seed replay; native visual/input and replay qualification pending.
- Custom Match C2 IDs use full-line scoring; C1 remains legacy. Native checkpoint/replay qualification pending.
- 54 L/T/cross fixtures passed. Tough greedy simulation 37/96; exhaustive solvability not established.
- Outstanding: dedicated cascade and Endless replacement fixtures, highlight crossfade, native rendering and menu animation review.
