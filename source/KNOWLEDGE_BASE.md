# Project knowledge base

## Architecture and conventions

- SDL2 C/C++ Windows x64 game; `main.c` coordinates menus, input and rendering; `game.c`, `match.c`, `scatter.c` contain mode logic; `packs.cpp` handles artwork. Feature headers hold shared UI, settings, records, awards and persistence helpers.
- Logical rendering canvas 1280×720, proportional display scaling. Keep input and render geometry aligned. Falling uses fractional destination rectangles, elapsed time and row-relative speed, not physical pixels.
- Falling: eight columns; nominal starting rows 5/6/7, styles 1/3/5, rotations 1/2/4 for Easy/Normal/Tough. Starting rates approximately 2.31/2.54/2.80 rows/min; capped progression. EASY assistance only levels 1–3. Targets introduced in safe positions across rows, not in danger zone. Active Falling sessions are not restored; records and lifetime statistics persist.
- Shared rings, artwork preferences, heritage typography, Coverflow and pause conventions should remain consistent. Preserve accessibility of touch targets and avoid overlap.
- Preserve existing seeded Game IDs and historical records where possible; do not silently reinterpret incompatible IDs. Checkpoint and lifetime writes use atomic replacement and backup mechanisms where implemented. Keep personal saves and caches out of source control.
- Runtime assets: `fluent3d.rgba`, `arcade.rgba`, `AUDIO/`, `MUSIC/`, bundled images and SDL2.dll. Preserve all third-party notices. Asset manifests are authoritative for provenance.
- Build with LLVM-MinGW and SDL2 2.30.12 using MAKE.BAT. Retain test source files; distinguish host tests, cross-compilation and native execution. The P181 source cross-linked successfully; native qualification is not complete. The supplied player executable differs in hash from the independent cross-build; no reproducible-build claim is made.
- Keep the public source README, current TODO and this knowledge base current; keep historical build reports outside public distribution. Single-player closure precedes stable release; no multiplayer work is scheduled.

## Falling Things P182
New F4 IDs encode starting category and seed. EASY=0, TRICKY=5, TOUGH=10; absolute level = start + completed groups/4. Score multiplier is level+1. Density grows from 32 to 64 objects; sizes 48–74 logical pixels, six-pixel minimum separation, 122-unit reference pitch for speed, capped at ten reference rows/minute. Scatter cloth selected from seed. New target excludes all IDs touching danger boundary (y=510). Replenishment uses safe upper objects. Found artwork fades over 250 ms to 0/45/90 alpha by level band. Existing F2/F3 grid generators remain for replay. Record structure unchanged; initials indicate occupied records so level zero is valid. Native qualification pending.

## P183 Falling Things population
F5 uses a separate 96-slot scatter field; zero size marks an available slot. EASY found objects release slots after 250 ms; replacements are placed in safe gaps with bounded attempts and fade in over roughly 333 ms. Failed placement leaves a slot vacant for retry. Population target is 45 + 3 per level, capped at 90. Spacing decreases by band (5/3/1 logical pixels); artwork sizes decrease to support density. Speed is 2.31 rows/min times 1.084472^level, capped at 12 rows/min. Target selection excludes danger intersections; replenishment prioritises safe candidates when no safe target is visible. F4 retains the previous scatter generator and F2/F3 the existing grid paths. Records and HUD unchanged. Native replay and visual qualification remain outstanding.

## P184 Falling Things
F6 IDs select the revised placement; F4/F5 retain their earlier paths. Placement samples candidate positions and prefers greater clearance; Tough allows up to 8 logical pixels of overlap along the separating axis. Artwork size ranges retained from P183 except no smaller fallback. Full onscreen bounds determine replenishment count; 24 spare slots accommodate partially visible Things. Found opacity is 0/77/115 out of 255 by level band. HUD and speed unchanged. Placement is best effort and can fall below target in crowded fields.

### P185 Falling hit-testing
Selection uses half-open intersection with the playfield (80,20)-(740,610), or legacy (0,80)-(920,560). Pointer must be inside both the field and nominal artwork square. Reverse drawing order selects the topmost uncollected object; collected objects do not intercept clicks. Missed targets are charged only when their nominal top reaches the bottom. Density accounting and safe next-target restrictions are unchanged. Animated EASY artwork retains stable nominal hitboxes.

## P186 Match menu
`matchmenu94.h` owns menu focus (0 puzzle, 1 endless, 2 difficulty, 3 back) and modal state (1 resume/new/cancel, 2 replacement confirmation). Escape/B backs out one modal level. Existing Endless checkpoint loading and writing are unchanged. Single Puzzle has no standard checkpoint. Custom Things F7 clipboard replay accepts legacy M IDs as well as custom IDs; legacy Endless replay asks before replacing a checkpoint. No Falling gameplay changes.

## P187 Match Things preview
`matchfocus60` in `heritage_ui49.h` uses six deterministic 6x4 snapshots and three gravity origin maps, independent of live Match state. The 10-second timeline demonstrates adjacent vertical/horizontal swaps, shrinking matched tiles, gravity/refill and a second automatic match. Inactive covers show the static first board through existing greyscale processing. The loop fades through the palette background. Menu description: SWAP, LINE UP 3+ TO COLLECT. No save format or gameplay engine changes.

## P188 Match tutorial
Coverflow uses a 6x4 independent scripted board, one horizontal swap (indices 15/16), then three match masks (57344, 532608, 3670016). Each clear has a visible hold and shrink, followed by interpolated gravity/refill using per-cell source rows including negative rows above the clip. Eleven-second loop fades through the background. Inactive preview resets its clock. No live Match state or checkpoint changes.

## P189 Coverflow captions
The Match preview publishes its current stage label to hmenu49; only the selected Match card uses that label. The board is centred in the 420x278 preview region. Draw the four selection edges after preview rendering. Preserve the P188 stage clock and gravity arrays.

## P190 — Match tutorial pacing
The 16.6-second loop retains P189 motion durations (700 ms swap/clear; 1100/1400/1100 ms gravity). Initial reading hold 1500 ms, match holds 1200 ms, refill holds 800 ms, final summary 2200 ms before 500 ms fade. Caption remains stable throughout each action; initial swap instruction replaces the mid-swap caption change. No gameplay or persistence changes.

## P191
Standard new Single Puzzle uses M2-d1-XXXXXXXX; M-dc-XXXXXXXX remains legacy. Candidate generation uses original witness generator on up to four seeds (golden-ratio offset), ranks legal and objective-bearing swaps, prefers full objectives, and preserves original public seed. Move allowance uses witness length plus difficulty margin (85/35/25/15/10 percent, rounded up). No Match struct or checkpoint layout changes. Fifth difficulty exposed; Endless validation accepts it. Existing replay paths accept M2. Native replay and checkpoint verification pending. P192/P193 approved presentation work recorded in TODO.

## P192 mode tutorials
matchmenu94.h uses independent per-card clocks, pauses inactive cards and modal dialogs, and reuses P188 deterministic board/origin arrays. Single Puzzle demonstrates three objectives and a finite move counter; Endless demonstrates replacement objectives and no move limit. No gameplay state is mutated. Existing fadecard149 path retained. Native visual testing pending.

## P193 Match results
`matchresults193.h` owns results presentation and navigation; stable completion still commits existing lifetime/custom records in the original path. Standard puzzle best times are isolated in MATCH_BEST193_<difficulty>_<generator>.DAT, replaced atomically on improvement. Custom records remain unchanged; the existing Experimenter achievement is displayed when newly earned. Results use actual MatchStats155 fields; 6+ is the largest available bucket and multi-match turns are not relabelled as super combos. Game IDs are not rendered. Native verification remains pending.

## P194 tutorial rendering
Inactive previews must render at phase zero; cache keys include phase to avoid stale snapshots. Endless tutorial uses individual replacement after each completion hold. No gameplay or save changes. See TESTING_P194.md.

### P195
Match struct and difficulty indices unchanged. Stable cascade resolution prioritises objective completion over exhausted budget and dead-board failure. Negative done values distinguish exhausted moves (-1) and no legal moves (-2). Generator witness simulation retains legacy automatic fill (challenge=-1). Endless shuffle uses match-free legal weighted fill, does not change score, goals, moves or statistics; manual phase 6 blocks input until animation ends. S / controller X / HUD button. Failed custom results no longer enter finish138; lifetime commits and checkpoint retirement remain independent.

## P196
Phase 6 now lasts 3000 game-clock ms for manual and automatic Endless recovery. The final legal board is generated once; intermediate animation is presentation only. Automatic recovery commits the preceding turn's lifetime contribution when entering phase 6, then saves on stable exit. HUD uses rings without duplicate bars, essential counters, compact controls and existing statistics panel. Existing checkpoint format unchanged. Full-screen grayscale uses SDL readback; native performance and appearance pending. Existing UI sound reused.

## P197
Match HUD uses cyan/amber/lavender objective accents in Arcade palette; other palettes retain their configured accent. Completed objectives green. Puzzle remaining moves amber at 6 or fewer, red at 3 or fewer. STATS text replaces ambiguous bars without changing hitbox. Cursor hidden during phase 6; three-second shuffle timing and engine unchanged. Build identity corrected from stale P195 to P197.

## P198 countdown presentation
`movesring198` uses the existing `progress149` anti-aliased arc. Original `Match.budget` and `Match.moves` determine remaining fraction; session identity, seed and budget reset presentation state. No persistent fields or engine changes. Critical pulse is visual only. Save failure label moved below ring to avoid overlap. Native visual qualification pending.

## P199 scoring
`scoring199` appended to Match; zero retains unique-cell credit, one credits each maximal matching direction. Compute credits before mutating board. Physical clear statistics and run counters unchanged. Standard new games use M3; M/M2 and custom IDs retain old semantics. New personal best namespace separates M3. Checkpoint readers accept previous struct size and zero-initialize new field. Native migration pending. Generator witness simulation shares credit implementation; existing spare percentages retained.

## P200
Results module now uses three illustrated statistics, faded drifting objective artwork, separate detail view and three vertical menu choices. Replay retains seed and scoring version. Custom C2 IDs retain payload length but salt the checksum to bind version; C1 decoding remains unchanged. New Custom Match launches set scoring199; saved Match layout unchanged. Native verification pending.
