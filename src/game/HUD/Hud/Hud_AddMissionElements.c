#include <nitro/types.h>

typedef struct {
    u8 a;
    u8 b;
} Pair_02007e44;

typedef struct {
    u8 pad[0x4c];
    void *f4c;
} UnkG_02007e44;

extern Pair_02007e44 kMissionRaceCounterFlags;
extern Pair_02007e44 kMissionEliminatorCounterFlags;
extern UnkG_02007e44 *gRace;

void Hud_AddElement(void *, s32, void *);

#pragma thumb on

void Hud_AddMissionElements(void *o, u32 mode)
{
    Pair_02007e44 a;
    Pair_02007e44 b;

    switch (mode) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 11:
        Hud_AddElement(o, 4, NULL);
        Hud_AddElement(o, 7, NULL);
        Hud_AddElement(o, 11, NULL);
        break;
    case 2:
        Hud_AddElement(o, 9, NULL);
        a = kMissionRaceCounterFlags;
        Hud_AddElement(o, 1, &a);
        Hud_AddElement(o, 7, NULL);
        Hud_AddElement(o, 0, NULL);
        break;
    case 3:
        Hud_AddElement(o, 9, NULL);
        b = kMissionEliminatorCounterFlags;
        Hud_AddElement(gRace->f4c, 1, &b);
        Hud_AddElement(o, 5, NULL);
        Hud_AddElement(o, 7, NULL);
        break;
    case 8:
        Hud_AddElement(o, 9, NULL);
        Hud_AddElement(o, 4, NULL);
        Hud_AddElement(o, 7, NULL);
        break;
    case 10:
        Hud_AddElement(o, 3, NULL);
        Hud_AddElement(o, 7, NULL);
        break;
    case 16:
        Hud_AddElement(o, 7, NULL);
        break;
    case 0:
    case 1:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
}

#pragma thumb reset
