# Remaining work

In this order:

1. Merge the open work branches (races, performance, review, menus, saves, sweep, music cues) and test the result.
2. 60 frames per second with sound, in single-player and split-screen races.
3. Every track, character, mode and menu; saves and VMU display; limitations written down.
4. CDI image of the finished game. The deliverable has to be a CDI, not a GDI.
5. Only when 1 to 4 are done: enlarged textures.
   - Enlarge the textures of the user's extracted files with waifu2x or a model that suits them better,
     chosen by comparing samples of each kind (tracks, vehicles, characters, menus, fonts, icons).
   - No or minimal noise reduction, no smearing: detail of the original must survive. Leave a texture as
     it is where the larger one looks worse.
   - Keep hard transparency edges, tiling borders and palettes intact; check the texture memory (8 MB)
     and the frame rate again, and use compressed textures where needed.
6. Deliver two CDI images: one with the original textures and one with the enlarged ones.

## Taken from the Sonic Rush port

Its `dreamcast-port` branch (docs/dreamcast/) was compared with this one on 23 December 2026. Loop points
of the music, room above full scale, the reader thread, running out of music data, clipping between the
two views and the depth of the background are already solved here. Worth using later:

- Larger textures: 4-bit and 8-bit paletted textures whose 16-colour palettes are shared by content
  (GRAPHICS.md, section 3) need a quarter or half of the memory of the 16-bit textures used here. The
  palette memory may only be written when no picture that uses it is being drawn. Its `vram_budget.py`
  lists the need of each stage before anything is built.
- Delivery: its Windows and Linux kits hold the program and the converters, but no game data, and make the
  CDI from the owner's own ROM. The same is possible here, because the build already starts from the ROM.

It has not been tried on a real console either, so it answers none of the open hardware questions.

## State at the end of the interface work

All work branches are merged. After the last merge only a short test was run: three races, one mission, one
two-player race, and both CDI images as far as the name entry. Still open:

- Nothing has been run on a real Dreamcast.
- Two views fall to 30 pictures a second on the heaviest tracks (0-0, 0-2, 4-0, 4-1 and stretches of others).
- The full sweep, the menu tour and `test/ui_check.py` have not been repeated on the merged code.
- The last review of the menu pictures gave a list of small possible faults that was not worked through.
- The first CDI images did not start on a real console (it opened its CD player). Their session record named the
  data session as plain CD-ROM instead of CD-ROM XA. `make_disc.py --cdi` now writes the image with `cdi4dc`
  (build https://github.com/Kazade/img4dc, put it in the path or name it in `CDI4DC`). Confirmed: the console
  starts the disc as a game.
- With those images (v2) a real console stayed at a black screen. The cause is not known; it does not happen in the
  emulator. Looked for there without a finding: unaligned accesses (8 bytes too), illegal delay slots, use of the
  rest of a line after `movca.l`, accesses outside main memory and the devices, leftovers in main and video memory at
  power-on, TV and RGB cable, 50 and 60 Hz. Changed: every line of a vertex list is written back before its
  transfer. `boot.c` now shows the start-up step ("LOADING 4/9"), the registers after an exception or
  `arch_panic`, and where the main thread waits after 25 seconds without a picture. A blue border and nothing else
  means that KOS did not reach its video set-up. The next report from a console should name what is on the screen.
