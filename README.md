# GTA LCS NDS — Development build

This is an incremental Nintendo DS/DSi homebrew prototype, **not a completed GTA LCS port**.
It contains original placeholder geometry and basic prototype systems only. It does not include
GTA LCS source code, map, character models, textures, missions, audio or cutscenes.

## Included in this stage
- libnds ARM9 entry point and 3D scene
- simple low-poly street blockout
- controllable player marker and a test vehicle
- camera movement/rotation
- basic mission-state placeholder and HUD
- GitHub Actions workflow supplied separately as `build.yml`

## Controls
- D-pad: move player
- A: enter/exit test vehicle
- B: toggle mission test state
- L/R: rotate camera
- X/Y: change camera distance
- START: reset scene

## Build
Requires devkitPro devkitARM, libnds and ndstool. Run `make`.
The CI workflow is in the separately supplied `build.yml`. Put it in your GitHub repository at:
`.github/workflows/build.yml`.

## Important
A real LCS port requires legally usable game source and assets plus major platform work.
The previously supplied `gta-lcs-recomp` project targets desktop and requires a PS2 disc image
to generate its PC code; it is not an NDS codebase. This prototype cannot use it directly.
