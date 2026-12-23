#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 RakuRaku_MakeMessage(u8 *p0) {
    *(u8 *)p0 = 0;
    *(u8 *)((u8 *)p0 + 0x1) = 0;
    *(u8 *)((u8 *)p0 + 0x2) = 0;
    *(u8 *)((u8 *)p0 + 0x3) = 0;
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u8 *)((u8 *)p0 + 0x5) = 0;
    *(u8 *)((u8 *)p0 + 0x6) = 0;
    *(u8 *)((u8 *)p0 + 0x7) = 0;
    s32 t0 = ((s32 (*)())RakuRaku_WriteRecord)(((u8 *)p0 + 0x8));
    *(u16 *)p0 = ((t0 - (s32)p0) - 0x8);
    return (t0 - (s32)p0);
}

#pragma thumb reset
