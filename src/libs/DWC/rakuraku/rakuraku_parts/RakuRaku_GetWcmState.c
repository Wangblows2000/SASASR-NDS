#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 RakuRaku_GetWcmState(void) {
    return *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x2c);
}

#pragma thumb reset
