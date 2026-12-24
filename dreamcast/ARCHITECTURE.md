# Dreamcast port: architecture

The port compiles the decompiled game (`src/game`, `src/engine`, parts of
NitroSystem and the portable parts of NitroSDK) directly for the SH-4 and
replaces everything that touched Nintendo hardware with native code in
`dreamcast/platform/`. No Nintendo CPU or GPU is emulated. The original SDK
function names (`OS_*`, `GX_*`, `SND_*`, `FS_*`, …) stay as the interface
between the game and the platform code, so game logic stays unchanged.

`dreamcast/excluded_sources.txt` lists the original files that are not built.
`dreamcast/include/dc_port.h` is forced into every file;
`dreamcast/include/dc_platform.h` is the internal interface between the
platform modules.

## Data

The repository holds no game data. `dreamcast/tools/gen_data.py` writes the
constant and initialised data of the original program from the user's own ROM
as SH-4 assembler with relocations. Asset files are read from the user's
extracted ROM and converted for the disc by `dreamcast/tools/`.

## Modules (`dreamcast/platform/`)

| File | Job |
|-|-|
| `video.c` | PVR start-up, frame begin/end, vblank, list order |
| `gfx3d*.c` | geometry commands, matrices, lighting, fog, display-list compiler, texture cache |
| `gfx2d*.c` | background and sprite layers of both former screens as PVR quads, screen layout |
| `snd*.c` | channels, sequencer/music streams, movie audio on the AICA |
| `voices.c` | keeps the shouts of the racers in memory during a race |
| `os.c`, `mi.c`, `fs.c`, `misc.c` | threads, time, memory, files, clock |
| `input.c`, `vmu.c`, `save.c` | controllers, rumble, VMU screen, saves |
| `notice.c`, `notice_text.c` | messages about VMU, controller and disc in the game's own box and font |
| `runtime.c` | compiler helper functions |

## Screen

The DS screen is 256×192 and the output 640×480: both are 4:3, so one DS pixel
is 2.5 output pixels in both directions. 3D is drawn at the full 640×480. The
content of the second DS screen is placed on the same picture by the layout
table in `gfx2d_layout.c`.

## Menus

The menus are the game's own: bytecode scripts (`FrontEndScripts.sbn`) that
play scenes of UI packages (`Resource/SumoToolResources/Assets`). Two tools
change these files on the way to the disc: `patch_ui.py` texts, button names
and button pictures in all languages, `patch_scripts.py` the menu structure
(the network entries go, "multiplayer" opens the lobby of the two-player game).
Both check that they find the expected original.

`gfx2d_layout.c` decides where each quad goes. All pages use one grid inside the
margins that a television may hide (24 pixels at the sides, 20 above and
below): title and button hints at full width, between them two columns of 288
pixels with a common top line, the card of the former upper screen to the left
and the list of the lower one to the right. A list without a card stands in the
middle. `kFrames` holds the visible edges of the frames whose scene differs from
the usual one, by the key of the group; `fit` places them in their column.
Nothing is cut at the edges of the former screens while a page is a menu, and
small pictures are stored at twice their size with repeated pixels, so that
their strokes stay equally thick (`gfx3d_menu`). `stand` puts the texts of a card at
one distance from its frame and in the middle of their strip, after measuring
them as the game does; `own_texels` keeps the filter inside each glyph.

`dreamcast/test/ui_check.py` visits the pages of a test build (`DC_TEST=1`) and
saves pictures and draw lists (`run`); `check` reports sprites that are cut or
stretched, texts too close to their frame or on one another, and pixels outside
the margins.

The panels of a race are put together from pieces of one frame, that of the race times; digits, stars, faces
and icons are moved whole on it. `test/ui_check_hud.py` reports what is cut, open, overlapping or too near the
edge in saved states of a running game.

## Time

The game runs one update per vblank at 60 Hz and falls back to two updates per
drawn frame when it is late, as in the original. The "vblank interrupt"
handler of the game is called synchronously from `OS_WaitVBlankIntr`, after
the PVR vblank, so it never races with the main thread.

## Buttons

DS A and B are swapped, and X and Y are swapped, so that each button keeps its
position: DS A (right) is Dreamcast B, DS B (bottom) is A, DS X (top) is Y,
DS Y (left) is X. Prompt text and button graphics follow the same mapping.
Select is L + R + Start. A + B + X + Y + Start returns to the title, and from
the title to the console's own menu.

## Saves

The game reads and writes a 64 KB image of the former backup chip in memory. A
low-priority thread packs it and writes it to a VMU about a second after a
change: 17 blocks for a new save, a little more for each saved ghost. The two
file names `RACEDATA_01` and `RACEDATA_02` take turns, so the old file goes only
after the new one is complete. A save with another number, or a damaged one, is
never replaced without a question. The first save found in any port is loaded.

The language comes from the console's settings. The picture is always 60 Hz: VGA,
or 480i with NTSC timing for RGB and TV cables, also on PAL consoles.

## Speed

- A display list of the game is translated once (`gfx3d_dl.c`): strips become batches in main memory with
  one bounding sphere and box each, the skins of the characters units sorted by matrix. A batch that is
  completely visible goes through one of the loops in `gfx3d_vtx.s`; clipping is only done for batches that
  reach a plane of the view. The game changes lists in place, so each one is compared once per picture.
- `gfx3d_run.c` links the parts of a translated list: every batch knows its material and its joint. Both are
  kept with everything that follows from them (header, light colours, joint matrix) until one of their words
  changes, so the second view of a split screen only compares words, places the model and transforms
  vertices. Lists with a command that it does not know are executed by `gfx3d_dl.c` as before.
- For materials with front sides only, each strip has its planes: a strip whose triangles all face away from
  the camera is left out before its vertices are transformed.
- The picture lies in the lines 16 to 495 of a frame buffer of 512 lines. Then the edge between the two views
  of a split screen is the edge of a row of tiles, and the PVR leaves out what is beyond it. Everything that
  gives the PVR coordinates adds `GFX_TOP` to y.
- `gfx2d.c` keeps the rectangle of each sprite of the last picture and uses it again while the words of the
  sprite table and the windows, regions and fades around it are the same.
- The three polygon lists are written to main memory and sent by DMA when the picture is complete. The
  PowerVR draws during the next picture.
- The instruction cache holds 8 KB and has one place for each address. `hot_functions.txt` gives the order
  of the functions of a race, found with traces of `tools/perf.py`, and the room of each, so that a small
  change of one does not move the others. Functions that it does not name are
  linked behind them, so nothing breaks when it is out of date, but the order should be renewed after larger
  changes.
  The variables begin at a fixed place of the 16 KB data cache (`gen_build.py`), for up to 21 KB of memory:
  without that, 8 KB more code made a race 2 to 5 % slower.
- A texture is decoded when it is first drawn. A new part of a track brings many at once, so `gfx3d_tex.c`
  works in blocks of 4x4 texels: one cache line of the twiddled image.
- `MainLoop_RunFrame` counts the work of the frame end, which the DS hardware did by itself, and changes to
  two updates per picture when one update would take more than 16.3 ms.
  A vertical blank comes every 16.68 ms. What the two timers do not see took 0.18 ms on average and at most
  0.28 ms in a profile of three pictures (track 0, two views), so the margin is small.
- Cost in the timing model, updates 8 to 1207 of a race of the computer on all 24 tracks and 3 arenas: one view
  with 6 racers takes 39 to 58 % of a vertical blank on average, two views with 4 racers 70 to 105 %. The start
  grid and the open parts of some tracks (0-2, 0-0, 4-1, 4-0 most of all, written theme-track) stay above 100 %
  with two views and run at 30 pictures per second.
- `prepare.c` runs at the end of `Race_Init`: it translates the display lists of all loaded models and decodes their
  textures, so that this work does not fall into the race. It stops when 1 MB of main or 768 KB of texture memory is
  left. Lists whose vertices depend on state that is only known when they are drawn, and textures that the game
  changes, still cost their time at first use.

### Enlarged textures

`make_disc.py --hires` makes a second disc, `build/dc/sasr-hires.cdi`, that also has `hires/*.hrp`: textures of the
game enlarged offline to twice the size. Without these files `hires_on` stays false and nothing changes.

- `tools/pack_textures.py` packs the pictures in `build/dc/hires/png`. The name of a picture is a 64-bit FNV-1a hash
  of the original's kind, format, size, texels and palette (`enlarged` in `gfx3d_tex.c`, `enlarged_sprite` and
  `enlarged_layer` in `gfx2d.c`). The caches compute it when they make a texture and use the enlarged one if there is
  one. Texture coordinates are relative to the size, so only the header changes.
- Most are VQ textures, 2 bits per texel and up to 2 KB of code book (`tools/texture_vq.c`, own code). Small ones, and
  those that VQ would change visibly, have 16 bits per texel. Square 3D textures have mipmaps with a
  bias of 0.25; the smaller levels keep the grain of the picture (`levels_of`), or distant grass becomes a flat green.
- `hires.c`: a race reads three kinds of files while it loads. Those of the track and of its characters go to texture
  memory; `race.hrp`, what all races share, stays in main memory and is copied from when used. Nothing is read
  during a race. Menus load only the table of `menu.hrp` and read a picture when it is first shown.
- If memory runs out, the end of a file is left out and the originals are used.

### Interrupts and disc

- Interrupt handlers that wake a thread call `thd_schedule`. Otherwise the thread waits for the next timer
  tick, up to 10 ms, and misses the vertical blank.
- `disc_order.txt` is the order of the files on the disc. A seek takes longer than reading 100 KB.
  During a race only the music is read: `voices.c` puts the shouts of the racers into main memory while the
  camera flies over the track.
