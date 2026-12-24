# Enlarged textures for the optional second disc

`dreamcast/tools/upscale_textures.py` enlarges the game's own textures to twice their width and height. It works
offline on the user's extracted files and writes to `build/dc/hires` (not in git). No texture, pack or model
belongs into the repository. The normal disc does not contain or need any of this.

    python3 -m venv --system-site-packages build/dc/hires/venv
    build/dc/hires/venv/bin/pip install ncnn numpy pillow
    build/dc/hires/venv/bin/python dreamcast/tools/upscale_textures.py run       # stop and continue at any time
    ... upscale_textures.py report | sheet OUT.png [KEY|PLACE ...] | list | match RAM.bin

`run` makes only what is missing. A new `VERSION` in the tool makes everything again. Run `rebuild.sh` before, so
that the button pictures changed by `patch_ui.py` (in `build/dc/disc/data`) are found too.

| File in `build/dc/hires` | Content |
|-|-|
| `png/<key>.png` | RGBA, 2x; one for each texture that is worth it |
| `groups.txt` | `PLACE KEY KEY ...`; place = track folder, character folder, `menu`, or `race` (effects, items, traps, HUD) |
| `index.json` | every texture: name in the files, size, format, borders, places, result and errors |
| `state.json` | what is finished |
| `models/` | downloaded once, SHA-256 checked |

## Key

64-bit FNV-1a, little-endian, over: u8 kind (0 3D texture, 1 sprite, 2 whole background layer), u8 DS format,
u16 width, u16 height, u8 colour 0 transparent, u8 0, the texel bytes, the palette words. Of the palette only the
words from the first to the highest one that the texels name count, because behind a short palette other data
follows in memory. Colour 0 is only looked at for formats 2 to 4. A sprite has its tiles in reading order and
format 3 or 4; a layer is its finished picture of 16-bit pixels (format 7).

## Where the textures come from

- Packs (`.sttex`, files `*t` of a track) with the palettes that the lists (`.stmap`, `*m`) give each material.
  The display list says whether a texture repeats or is mirrored.
- Effects (`.ntft`/`.ntfp`), always format 6, with the sizes that the program sets.
- `PTEX` blocks of the UI packages, and the pictures of `Resource/SumoToolResources/texture` that the menus load into
  such a block. These have no size in the file: the tool takes the shape used by the menus in which neighbouring
  pixels agree best.
- Sprites by cell (`NCER`, `NCGR`, `NCLR`) and layers (`NSCR`) as named by the `.pkg` lists.

`match` compares with a dump of the running game (`play.py ... dump:0x8c000000:16777216:NAME`, same build).
Checked in three races (18 characters, tracks SSH_easy, JSRF_medium, HOTD_hard) and in the licence and name menus:
every texture in the caches was found, except an empty 8x8 sprite and one 32x32 sprite on JSRF_medium, which was not
examined further. Not found offline: pictures that the program makes at run time. Two old pictures of the texture folder
(`Charsel_topbox_char_sonic`, `Charsel_topbox_vehicle_sonic`) fit no block of the menus and are left out, and so are the
test tracks.

## Model

waifu2x, network "cunet", 2x, noise level -1, that is without any noise reduction, run by ncnn on the processor.
Looked at next to the original and Lanczos, on walls, stone, foliage, faces, signs, vehicles, effects, fonts, icons:

| Model | Licence | Mean difference when reduced again (4 samples, of 255) | Judgement |
|-|-|-|-|
| waifu2x cunet, -1 | MIT | 0.5 to 1.6 | sharp edges, stone keeps its grain: used |
| waifu2x photo, -1 and 0 | MIT | 0.7 to 3.6 | very close, edges a little rougher |
| Lanczos | - | 1.6 to 7.7 | blurred |
| SwinIR classical x2 | Apache 2.0 | 1.8 to 10.5 | makes the dither pattern stronger |
| Real-ESRGAN general x4v3, also wdn | BSD 3-clause | 2.7 to 14.2 | wipes grain away |
| RealESRGAN x2plus | BSD 3-clause | 4.9 to 19.2 | wipes grain away, invents shapes |
| PBRify RPLKSRd V3 | CC0 1.0 | 3.1 to 13.5 | soft, colours fade |
| 4xTextures GTAV rgt-s | CC BY 4.0 | 2.5 to 15.1 | keeps grain, but darker, and more than 40 times slower |
| 4xTextureDAT2 otf | CC BY 4.0 | 3.6 to 13.9 | clean lines, invents shapes |

The 4x models were reduced to 2x for this. Noise level 0 of cunet looks nearly the same with twice the difference.
Tools: ncnn (BSD 3-clause), NumPy (BSD), Pillow (MIT-CMU); only for the comparison PyTorch (BSD) and spandrel (MIT).

## What is done with a picture

1. Transparent pixels take the colours of their neighbours, so no dark fringe comes in.
2. A chessboard of two near colours (up to 20 of 255 around the mean) that goes on over several pixels is levelled.
   Without this the model draws fine lines into dithered shading. Single grains stay. Nothing else is smoothed.
3. A border of 24 pixels: the picture itself where it repeats, its mirror image where it is mirrored, else its edge.
   A part of a sprite sees the rest of the sprite there, so no seams appear between the parts.
4. The model enlarges the colours and is then held back (`restrain`): no pixel leaves the range of the 3x3 original
   pixels around it, so there are no halos and no contrast that was not there. The more pixels wanted to leave it, the
   more the model makes up on this picture (it slanted the bars of small grids and turned rows of dots into stripes):
   up to three quarters of the result are then simple mixing. The difference to the original after reducing is added
   back softly.
5. Cut-outs keep a hard edge (0 or 255). Their mask follows the rule of Scale2x, because the model copies the steps
   of a pure mask: slopes get finer steps, single pixels and thin lines stay.
6. Soft transparency (formats 1 and 6) goes through the model on its own and is held back in the same way. Where the
   model strays from the original (foam, noise) or most of the picture is half transparent (glows, flashes) simple
   mixing takes its place, or it would draw curls and make hard stars of soft ones.
   A picture in these formats that is only clear or solid counts as a cut-out: with soft edges the game would draw it
   after the glass in front of it (the question mark in the item box).

The original stays (no PNG) for one colour, for completely transparent parts, when the model differs by more than 12
of 255 on average, or when nothing differs from the mixing of the PowerVR by 3 or more. Pictures down to 8x8 are
enlarged too: digits, map icons and frames gain from it.

2x and not 4x: with VQ compression a 2x texture takes 8 bits per original pixel instead of 16, a 4x one 32, which does
not fit; and beyond 2x the model would have to invent.

## Last run

2486 textures: 2448 enlarged, 30 of one colour, 2 transparent and 6 without a gain keep the original. About half an
hour on 4 shared cores. Reduced to the original size the finished pictures differ from the original by 1.27 of 255
(median), 95 % by less than 4.3, the worst by 9.0; most of it is the levelled dither pattern. The visible area of
cut-outs is 0.94 to 1.11 times the original.

## Compared in the running game

Both discs drove the same race on all 24 tracks and in the 3 arenas, with pictures at race frames 240, 700 and 1200, and
went through 114 pages of the menus and 9 races in split screen. Faults found this way and removed: slanted bars and
halos on small grids, hard stars instead of glows, item boxes drawn in the wrong order, flat grass in the distance.

- Loading a race takes 1.6 to 2.2 s longer. The frame cost in the timing model is the same (43.1 % of a vertical blank
  on HOTD_easy, 40.9 % on JSRF_medium, both with and without).
- After loading, at least 1.7 MB of texture memory and 4.4 MB of main memory are free with 6 racers. No file was cut short.
- A menu reads a picture when it is first shown: the old one stays up to about half a second longer.
- The disc takes 34:31 of 74 minutes, the normal one 31:02.
