#include <nitro/types.h>
#include "game/Network/NetController.h"
#include "game/Race/GameMode.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 NetController_AddState();

void NetController_OnPacket(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) != 0) {
        s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x77c);
        if (t0 != 0) {
            if (t0 != 1) {
                NetController_AddState(p0, p1, 0, 0);
            }
        }
    }
}

#pragma thumb reset
