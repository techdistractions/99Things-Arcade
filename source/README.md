# 99Things Arcade

A free Windows x64 visual-search and matching game. Current public preview: P181.

## About

99Things Arcade is a modern Windows remix of 99Things!, originally written in QuickBASIC for MS-DOS and designed for an 8088 with 256 KB RAM and four-colour CGA graphics. The original was inspired by KlickTock’s Little Things and Doodle Find. The Windows edition was developed with OpenAI ChatGPT as an experiment in bringing that original game to a modern platform. It is intended to remain free, not a commercial release. Visit https://4am.org/99 and https://www.klicktock.com/.

## Play or build

For playing, use the Windows distribution and its player README. For building, install LLVM-MinGW (Windows x64) under `TOOLS/` and SDL2 2.30.12 at `TOOLS/SDL2-2.30.12/x86_64-w64-mingw32`. Run `MAKE.BAT` from the source root. It produces `99Things.exe`, `SDL2.dll` and a local `OUTPUT.ZIP`; that ZIP is not the full player distribution. Keep the artwork atlases, audio, music and other bundled resources alongside the executable.

See [Knowledge base](KNOWLEDGE_BASE.md) for architecture and maintenance conventions, [TODO](TODO.md) for remaining work and [Player guide](PLAYER_GUIDE.md) for gameplay.

## Credits and licence

Original game and Windows adaptation: 4am / techdistractions, with OpenAI ChatGPT. Inspiration: KlickTock.

The game's About screen declares the original game public domain and free. Third-party assets retain their own licences; this statement does not override them.

- Microsoft Fluent Emoji — MIT.
- SDL2 — zlib licence; stb_vorbis — Sean Barrett, MIT/public-domain options.
- Music: Sheetwise Studio (Soft Rooms) and Abstraction / Tallbeard Studios — CC0; track list in `LICENSES/Music-tracks.csv`.
- Sound effects: Free SFX Library (robj1925) and its upstream contributors, including Kenney, JingleScript, PlinkFX, Plopsnd, SFX-Kit, Soundkit, Lavender and Stargate; original procedural sounds and a Wikimedia Commons humpback whale excerpt. See the source manifest for individual notices.
- TimGM6mb sample provenance: Tim Brechbill and David Bolton; retained GPL-2 notices in `SAMPLE_LICENSE.txt` and `SAMPLE_GPL2.txt`.

Full third-party notices are included in `LICENSES/`, `FLUENT_LICENSE.txt`, `LIBRARY_LICENSE`, `SAMPLE_LICENSE.txt`, `SAMPLE_GPL2.txt` and `MUSIC/`. Keep these with redistributed copies.

