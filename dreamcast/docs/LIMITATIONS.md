# What differs from the original, and what was never tried

## Never tried on a real console

Everything was tested in Flycast, never on a Dreamcast. Nobody has yet seen there:

- the CDI booting from a CD-R, the time the drive needs, and what a scratched disc does;
- the speed. The emulator has no caches and no memory bus. The figures of `tools/perf.py` come from a model
  of both. By that model one view keeps 60 pictures per second in most places; two views do not, and the
  game then makes two updates per picture (30 pictures, same game speed), as the original did when it was late;
- the picture on a VGA box, an RGB or an aerial cable, and the borders that a television cuts off;
- the sound of the AICA: level, balance and the change from one stream to another;
- a real VMU (write time, screen, battery), a Jump Pack, and pads other than the standard one.

## Differs from the original

- **One screen.** The content of the second screen (map, times, lists, cards) stands on the same picture, so
  many things have another place and size. Models and textures are those of the original, drawn in 640 x 480:
  they look coarse. The textures are filtered, the original did not do that.
- **Buttons** keep their place on the pad, so A and B, and X and Y, have changed names. The analogue stick
  works as a D-pad: the original knows only left, right and straight on, and so does the port.
- **No touch screen, no networks.** The menus for them are gone: Wi-Fi, friends' list, ranking lists,
  sending ghosts, playing from one card, and games of more than two people.
- **Two players** share one console and one picture instead of the original's up to four over the air. The
  modes, rules and tracks are those of the original network game. Both share the licence of
  player 1; it gets the miles of the better one.
- **Music** is a recording of the original note data, streamed from the disc, instead of being played live. It
  is cleaner than on the DS. Details: `MUSIC.md`.
- **The movie** was converted from the original's picture and sound; its size and rate are the same.
- **Saves** go to a VMU by themselves: 17 blocks, more with ghosts. Without a VMU nothing is kept, and
  the game says so. The number of saved ghosts depends on the free blocks.
- **Languages:** English, French, German, Italian and Spanish, chosen by the setting of the console. Japanese
  consoles get English.
- PAL consoles get 60 Hz only.
- The credits are untouched and still name the people of the networks and of the DS version.

## Taken over from the original on purpose

- "Single race options" and "time trial options" have no card: the left half is empty.
- A dark column, one DS pixel wide, stands at the left edge of the menu sky in the credits.
- If two all-star moves end within a second and a half, the race music stays silent for the rest of a
  single-player race.
- In a cup the list of tracks is read from the bottom to the top.
