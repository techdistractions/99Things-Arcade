# 99Things Arcade

<img width="480" height="270" alt="P181 gameplay screenshot" src="https://github.com/user-attachments/assets/e73a671d-c817-476b-8017-afdb03c15605" /><img width="480" height="270" alt="P181 gameplay screenshot" src="https://github.com/user-attachments/assets/605121f0-2882-4103-a245-aa4bec417f8b" />

**Windows x64 work-in-progress — P200 development preview.** Native compatibility qualification is ongoing; this is not a stable release.

99Things Arcade is a modern Windows remix of the original MS-DOS 99Things!, featuring Classic 99Things, Quick, Custom games, Match-3 Things, Scatter Journey and Endless, Falling Things, records and a Trophy Room.

## P200 highlights

- Reworked Match-3 Things **Puzzle Complete!** presentation: three illustrated statistics, softly animated puzzle artwork and simplified replay/statistics/main-menu navigation.
- Corrected scoring for intersecting match lines: each matching line earns its complete collection credit while each physical Thing is cleared once.
- Scoring-version identifiers preserve historical Standard Match and Custom Match Game IDs.
- Replay of the same seeded puzzle; improved cumulative gameplay statistics.

**Qualification is not complete.** Native UI, checkpoint migration, exact replay, dedicated multi-cascade and Endless objective-replacement tests remain pending. The TOUGH automated gameplay results are not exhaustive solvability evidence.

## Download and play

Download the full **Windows x64** archive from [Releases](../../releases), extract all files and launch `99Things.exe`. Keep `SDL2.dll`, both artwork atlases, `AUDIO/`, `MUSIC/` and bundled licence notices alongside the executable. Do not run the executable alone. Back up existing save and record files before testing WIP versions.

## Source and building

The cumulative **source archive** is distributed as a release asset. The scripts use LLVM-MinGW and SDL2 2.30.12. Run `MAKE.BAT` from the extracted source root with the matching Windows toolchain under `TOOLS/`; bundled runtime assets are also required.

The original game's About screen declares the original game public domain and free. Third-party artwork, audio and libraries retain their individual licences; see the source archive licence and attribution files. The project is intended to remain free.

More information: [P200 notes](RELEASE_P200.md) · [P181 notes](RELEASE_P181.md) · https://4am.org/99
