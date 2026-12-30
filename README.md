# 99Things Arcade

**Work-in-progress Windows x64 game — P181 tester snapshot.** This is not a stable or final release.

99Things Arcade includes Classic 99Things, Quick, Custom, Match Things, Scatter and Falling Things. The current Falling Things work features a compact neon-framed playfield, configurable difficulty, target and level rings, progressive density, smooth scrolling and optional early-level EASY danger assistance.

## Installing a Windows tester build

The intended binary distribution contains `99Things.exe`, `SDL2.dll`, `fluent3d.rgba`, `arcade.rgba`, `AUDIO/`, `MUSIC/` and all required third-party notices. Extract the complete archive into a writable directory and run `99Things.exe` on Windows 10/11 x64. Do **not** download or run the executable alone; its supporting files are essential.

## Source

The cumulative P181 source is based on P175 plus overlays through P181. Build scripts use LLVM-MinGW and SDL2 2.30.12. Native Windows runtime qualification is ongoing. The original game code has no blanket open-source licence declared; third-party licences are documented separately.

**Publication status:** The repository documentation is being prepared first. Do not mistake the presence of this README for the availability of complete downloadable source or a published GitHub Release. Those uploads must be confirmed separately.

## Status

Current tester focus: Falling Things play balance, user interface, performance, records, and compatibility across resolutions. Back up existing save/record files before trying WIP versions.

See [P181 release notes](RELEASE_P181.md) for the current changelog and limitations.
