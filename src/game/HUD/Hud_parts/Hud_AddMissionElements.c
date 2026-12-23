#include <nitro/types.h>
#include "game/HUD/Hud.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"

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
        Hud_AddElement(o, 4, (s32)NULL);
        Hud_AddElement(o, 7, (s32)NULL);
        Hud_AddElement(o, 11, (s32)NULL);
        break;
    case 2:
        Hud_AddElement(o, 9, (s32)NULL);
        a = kMissionRaceCounterFlags;
        Hud_AddElement(o, 1, (s32)&a);
        Hud_AddElement(o, 7, (s32)NULL);
        Hud_AddElement(o, 0, (s32)NULL);
        break;
    case 3:
        Hud_AddElement(o, 9, (s32)NULL);
        b = kMissionEliminatorCounterFlags;
        Hud_AddElement((Mgr_02007af4 *)gRace->hud, 1, (s32)&b);
        Hud_AddElement(o, 5, (s32)NULL);
        Hud_AddElement(o, 7, (s32)NULL);
        break;
    case 8:
        Hud_AddElement(o, 9, (s32)NULL);
        Hud_AddElement(o, 4, (s32)NULL);
        Hud_AddElement(o, 7, (s32)NULL);
        break;
    case 10:
        Hud_AddElement(o, 3, (s32)NULL);
        Hud_AddElement(o, 7, (s32)NULL);
        break;
    case 16:
        Hud_AddElement(o, 7, (s32)NULL);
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
