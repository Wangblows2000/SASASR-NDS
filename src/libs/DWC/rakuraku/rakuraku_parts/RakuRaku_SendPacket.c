#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void RakuRaku_SendPacket(s32 p0, s32 p1, s32 p2, s32 p3) {
    RakuRaku_Broadcast((void *)p0, (void *)p2, (void *)p3);
}

#pragma thumb reset
