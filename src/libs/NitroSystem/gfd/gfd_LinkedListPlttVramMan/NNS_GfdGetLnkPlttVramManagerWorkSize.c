/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_GfdGetLnkPlttVramManagerWorkSize(s32 p0) {
    return ((s32)p0 << 4);
}

#pragma thumb reset
