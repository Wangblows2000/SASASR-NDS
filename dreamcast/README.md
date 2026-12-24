# Building the Dreamcast port

The repository contains source code only. All game data comes from your own copy
of the European Nintendo DS cartridge and stays on your computer: `extract/` and
`build/` are ignored by git. Do not share the disc image.

## You need

- the extracted ROM in `extract/eur` (see `INSTALL.md`, steps 1 to 5);
- KallistiOS with its `sh-elf` toolchain (built with GCC 15.2, C and C++), plus
  the GMP development files for the small GCC plugin `tools/ds_layout.cc`;
- `ninja`, `genisoimage`, a host C compiler;
- Python 3.10 or later with `numpy` and `unicorn`. `unicorn` runs the original
  movie decoder once, on your computer, to convert the intro movie. Nothing of
  it goes on the disc.

Set `KOS_BASE` when KallistiOS is not where `dreamcast/env.sh` expects it.

## Build

```bash
dreamcast/build.sh
```

The result is `build/dc/gdi/sasr.gdi`. The first run converts music and movie and
takes some minutes. Later runs redo only what changed. After a change to the code
alone, `dreamcast/tools/rebuild.sh` compiles and renews the disc in seconds.

For a CD-R, `. dreamcast/env.sh && python3 dreamcast/tools/make_disc.py --cdi`
writes `build/dc/sasr.cdi` (31 minutes of a 74-minute disc) after a build.

For the disc with enlarged textures, put the pictures into `build/dc/hires`, then run
`python3 dreamcast/tools/pack_textures.py` (some minutes) and `make_disc.py --hires`, which writes
`build/dc/sasr-hires.cdi`. The other images stay as they are.

## Run and test

```bash
dreamcast/tools/emu.sh build/dc/gdi/sasr.gdi
```

This starts Flycast (`FLYCAST=` gives its path) with its built-in BIOS and full
framebuffer emulation. Other tools for development:

| Tool | Use |
|-|-|
| `tools/play.py` | scripted run: buttons, pictures, memory, call stacks |
| `tools/break.py` | breakpoints with registers and call stack |
| `tools/disasm.py` | the original ARM code of a function, from your ROM |
| `tools/perf.py` | cycles, cache misses and drawing work of each picture, per function |
| `tools/abi_check.py` | calls whose arguments do not fit the called function |
| `tools/worktree.sh` | a second working copy with its own build |

`tools/flycast-debug.patch` is optional. It makes Flycast report unaligned
accesses and jumps outside the program, which the real console does not forgive.

Flycast has no caches and no memory bus, so its speed says little about the console.
`tools/flycast-timing.patch` adds a model of both for `tools/perf.py`. Build it as a separate
copy of Flycast: it runs the interpreter and needs seconds for a picture.

## More

- `ARCHITECTURE.md`: how the port is put together
- `docs/MUSIC.md`: every music cue, its source, length and loop
- `docs/LIMITATIONS.md`: what differs from the original and what was never tried on a real console
