#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2di_SplitChar.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 NNSi_G2dSplitCharUTF16(u8 *p0) {
    s32 t0 = *(u16 *)*(u32 *)p0;
    *(u32 *)p0 = (*(u32 *)p0 + 0x2);
    return t0;
}

#pragma thumb reset
