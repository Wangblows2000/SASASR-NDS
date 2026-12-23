#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 RakuRaku_GetSettings(s32 p0) {
    memcpy((void *)p0, ((u8 *)&sRakuRakuSettings), 0xe8);
    return 1;
}

#pragma thumb reset
