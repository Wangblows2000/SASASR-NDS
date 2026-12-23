/* The shouts of the racers. The game reads each one from its card in the moment in which it is spoken.
 * A disc drive would stop the game for up to a third of a second, because its head has to leave the
 * music and to come back. So all files of the characters in the race (40 to 760 KB for each of them)
 * go to main memory while the camera flies over the track, and fs.c takes them from there. */
#include "dc_platform.h"
#include <stdio.h>

extern u8 *gRace, *gRacers[], gMainLoop[];
typedef struct { const char *name; u8 rest[0x14]; } CharacterName;
extern CharacterName data_02106144[];

#define S32(p, o) (*(const s32 *)((p) + (o)))
#define RACE_RACER_COUNT 0x774
#define RACE_STATE 0x77c
#define RACER_CHARACTER 0x83c
#define MAIN_LOOP_UPDATES 0x14
#define NUM_CHARACTERS 20
#define MAX_SECTORS 512

static void keep_voices(const char *name)
{
    static const char kKinds[][3] = { "As", "At", "In", "Ls", "Ne", "Po", "Wn" };
    u32 first = ~0u, end = 0;
    for (u32 kind = 0; kind < sizeof kKinds / sizeof *kKinds; kind++) {
        for (int i = 0; i < 10; i++) {
            char path[0x40];
            u32 a, b;
            snprintf(path, sizeof path, "Audio/wav/chvo/%s/%s_%s_%i.dsw", name, name, kKinds[kind], i);
            if (!dc_file_sectors(path, &a, &b)) break;
            if (a < first) first = a;
            if (b > end) end = b;
        }
    }
    if (end > first && end - first <= MAX_SECTORS) dc_files_keep(first, end);   /* they lie together */
}

/* Once per frame, in the main thread. */
void voices_frame(void)
{
    static bool active;
    static s32 loading;             /* number of the update that builds the race and loads its files */
    if (gRace == NULL || S32(gRace, RACE_STATE) == 0) {     /* no race, or the next one is loading */
        if (active && dc_files_drop()) active = false;
        loading = S32(gMainLoop, MAIN_LOOP_UPDATES);
        return;
    }
    s32 count = S32(gRace, RACE_RACER_COUNT);
    if (!active) {
        if (S32(gMainLoop, MAIN_LOOP_UPDATES) - loading < 10 || count < 1 || count > 8) return;
        active = true;
        for (s32 i = 0; i < count; i++) {
            u32 c = gRacers[i] != NULL ? (u32)S32(gRacers[i], RACER_CHARACTER) : NUM_CHARACTERS;
            if (c < NUM_CHARACTERS) keep_voices(data_02106144[c].name);
        }
    }
    dc_files_keep_frame();
}
