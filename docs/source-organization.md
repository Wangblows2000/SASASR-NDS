# Source organisation

`src/` is organised by what the code does in the game, not by how it was
decompiled. Each translation unit (TU) holds one function and is named exactly
like its symbol in `config/eur/arm9/**/symbols.txt`. The module (main, ITCM)
is recorded in `delinks.txt`, not in the path.

## Target layout

```
src/
  libs/
    NitroSDK/<lib>/      os, fx, gx, fs, mi, snd, card, ... (SDK 5.x)
    NitroSystem/<lib>/   g3d, gfd, snd, fnd, ... (if present)
    MSL/                 Metrowerks C/C++ library (string, stdio, math, new/delete)
    Runtime/             compiler runtime helpers, C++ ABI (__sinit, exception tables)
  game/<System>/         game code, by system (below)
  asm/                   original hand-written routines kept as CW asm (header says why)
  asm_fallback/          game functions still in asm because C did not match yet
  auto/  clones/         generated tiers, waiting for placement
  <agent>/               worker output, waiting for integration
include/
  nitro/                 basic types
  NitroSDK/ NitroSystem/ MSL/
  game/<System>/         shared struct/class headers, same names as src/game
```

## Game systems

Directories under `src/game/` are created only when evidence supports them:
strings, call-graph clusters, data references or SDK use. The prompt's list
(Race, RaceMode, Player, Characters, Vehicles, VehiclePhysics, AI, Camera,
Tracks/<Track>/…, Items, Weapons, Boost, Drift, Stunts, AllStarMoves, Menus, UI,
Results, Progression, Save, Audio, Effects) is a set of candidate names, not a
commitment. Record the evidence for every system directory in
`docs/research/`.

Placement rules:
- Character-specific code goes in `game/Characters/<Name>/`. Shared vehicle
  physics goes in `game/VehiclePhysics/`, never copied per character.
- Track-specific objects, hazards and scripts go in
  `game/Tracks/<Track>/<Kind>/`. Objects shared between tracks go in a shared
  directory.
- Do not put uncertain files in a guessed category. They stay in their
  current directory until evidence exists.

## Moving files

A move changes only the path. The build depends on `delinks.txt` entries, so
the lead updates the path there in the same commit and runs `ninja`,
`ninja verify` and `ninja report`. Never rename a symbol, move data or reorder
TUs to make the tree look tidier. Original object boundaries and link order
are fixed by the binary.
