# GTA LCS NDS — BlocksDS development prototype

This project is an incremental Nintendo DS/DSi homebrew prototype, not a completed GTA Liberty City Stories port.

## Build system
This project now follows the BlocksDS Makefile pattern used by the Lagoon project:
- `BLOCKSDS ?= /opt/blocksds/core`
- `BLOCKSDSEXT ?= /opt/blocksds/external`
- `include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile`

The GitHub Actions workflow is supplied separately as `build.yml`. Place it in your repository at `.github/workflows/build.yml`.

## Current prototype content
- ARM9 3D scene using libnds/OpenGL-style DS APIs
- simple original placeholder street and building geometry
- controllable player marker and test vehicle
- camera movement/rotation and basic HUD/mission-state test

No GTA LCS proprietary code, character models, map, textures, missions, audio, or cutscenes are included. A real port still requires substantial engine and asset work.

## Controls
- D-pad: move the player/test vehicle
- A: enter/exit test vehicle
- B: toggle mission-state placeholder
- Left/Right: rotate camera
- X/Y: zoom
- START: reset
