# Village Life v1.0 — Expanded World & Villagers

- World area approximately 500 x 500 world units, with hills and valleys.
- Procedural terrain surface, grass/soil variation, water, paths, forest zones.
- Layered procedural cloud formations, sun and atmospheric sky gradient.
- 15 villagers with different names, home/work positions and daily routines.
- Villager request system: each villager may have a random request, some have no request.
- Requests rotate after completion or on a new day; collect resources and deliver via E.
- Existing movement, farming, building, inventory, save/load and audio retained.

## Install raylib
- Download raylib https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
- Copy your existing raylib 6.2 directory to `third_party/raylib-6.2`.

## Build (MSYS2 UCRT64 PowerShell)
```powershell
Remove-Item .\build -Recurse -Force -ErrorAction SilentlyContinue
cmake -S . -B build -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_C_COMPILER="C:/msys64/ucrt64/bin/gcc.exe" `
  -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe"
cmake --build build --parallel 4
.\build\VillageLife.exe
```

## Controls
WASD move, Shift run, Space jump, mouse camera, E talk/collect/complete requests, F farm, G fish, I inventory, J journal,
P save, L load, H help, ESC opens the pause menu (New/Save/Load/Inventory/Quit).

## Notes
Terrain is rendered as a colored procedural heightfield made of triangles. This
version does not yet use external PBR texture maps or skeletal animation assets;
the ground has procedural color variation and geometric elevation. Clouds are
procedural 3D clusters. This is a large playable prototype, not a complete
commercial-scale Harvest Moon clone.

## v1.3.1 hotfix
Terrain triangle winding was corrected so the ground faces upward and is visible with back-face culling. A fallback base plane is also drawn below the heightfield.


## v1.0 menu and activities
- ESC opens a pause menu: New Game, Save Game, Load Game, Inventory, Quit.
- Inventory bag icon is displayed at the upper-right and can be clicked; I also opens it.
- NPCs with active requests display a gold exclamation marker.
- Building-house action has been removed.
- Farming uses F near farm plots. Plant seeds and harvest mature crops.
- Fishing uses G near the river bank (east side of the map); caught fish are added to Food.


## v1.0 keyboard-only controls
- Mouse input has been removed from camera and menus.
- ESC opens/closes pause menu.
- UP/DOWN or W/S selects menu entries; ENTER confirms.
- WASD controls player movement; camera follows automatically.
- Inventory is opened with I; no clickable mouse icon is used.
