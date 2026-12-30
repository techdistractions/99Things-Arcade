# 99Things Arcade
<img width="480" height="270" alt="P181_screen2_view_seed0_surface0_size3_mix1_20261231-001417-545" src="https://github.com/user-attachments/assets/e73a671d-c817-476b-8017-afdb03c15605" /><img width="480" height="270" alt="P181_screen9_view_seed101172837_surface7_size3_mix1_20261231-001534-700" src="https://github.com/user-attachments/assets/605121f0-2882-4103-a245-aa4bec417f8b" />


**Work-in-progress Windows x64 game — P181 tester snapshot.** This is not a stable or final release.

99Things Arcade includes Classic 99Things, Quick, Custom, Match Things, Scatter and Falling Things. The current Falling Things work features a compact neon-framed playfield, configurable difficulty, target and level rings, progressive density, smooth scrolling and optional early-level EASY danger assistance.

## Installing a Windows tester build

The intended binary distribution contains `99Things.exe`, `SDL2.dll`, `fluent3d.rgba`, `arcade.rgba`, `AUDIO/`, `MUSIC/` and all required third-party notices. Extract the complete archive into a writable directory and run `99Things.exe` on Windows 10/11 x64. Do **not** download or run the executable alone; its supporting files are essential.

## Source

Build scripts use LLVM-MinGW and SDL2 2.30.12. Native Windows runtime qualification is ongoing. The original game code has no blanket open-source licence declared; third-party licences are documented separately.

**Publication status:** The repository documentation is being prepared first. Do not mistake the presence of this README for the availability of complete downloadable source or a published GitHub Release. Those uploads must be confirmed separately.

## Status

Current tester focus: Falling Things play balance, user interface, performance, records, and compatibility across resolutions. Back up existing save/record files before trying WIP versions.

See [P181 release notes](RELEASE_P181.md) for the current changelog and limitations.
