# 99Things Arcade — P200 Preview

This Windows x64 work-in-progress preview includes the cumulative P200 source and player packages. Both published ZIPs are **byte-for-byte identical to the supplied packages**.

## Changes

- Match-3 Things: redesigned Puzzle Complete screen with three illustrated statistics, softly animated objective artwork, and three navigation actions: replay the same puzzle, view statistics, or return to the main menu.
- Full-line collection credit for intersecting T, L and cross formations while clearing each physical Thing once.
- New standard `M3` and Custom `C2` scoring versions, retaining historical Game ID behaviours.
- Preserved records, personal bests, HUD and existing play modes.

## Packages and SHA-256

- `99Things_Arcade_P200_PUBLIC_SOURCE.zip` — `b7adff8ad8607eb19efe9a424b4d9824545ff3daa81818dbf9d5ed159ceda82f`
- `99Things_Arcade_P200_PUBLIC_Windows_x64.zip` — `ac5a410df82b96d3fe8a02666ba808d99546ec65917d040526617899173a2b1e`

Extract the **complete Windows player archive** before running `99Things.exe` (Windows 10/11 x64). Back up existing save data when testing previews.

## Verification and outstanding qualification

Windows x64 cross-compilation and linking succeeded; 54/54 focused T/L/cross scoring fixtures passed. Custom C1/C2 encoding passed. Native Windows UI, checkpoint migration and exact seed replay tests remain outstanding. Dedicated cascade and Endless replacement fixtures remain pending; the TOUGH automated strategy's 37/96 completion rate is not a proof of puzzle unsolvability.

**Known packaging note:** The bundled `SHA256SUMS.txt` is inherited from the P181 player and its entry for `99Things.exe` is stale. The P200 executable's actual SHA-256 is `0b9cc9a88e74c9f7b17e123e6a012dd06b25838abf2b8c79825e13adabdaf6f7`; the GitHub release asset digests above are current.

The earlier P181 release and its assets are preserved.
