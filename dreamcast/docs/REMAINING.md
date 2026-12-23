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
