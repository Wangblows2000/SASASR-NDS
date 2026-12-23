// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

s32 ModsDecoder_SkipFrame(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x9c);
    if ((u32)t0 >= (u32)*(u32 *)((u8 *)p0 + 0xa0)) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x9c) = (t0 + 0x1);
    s32 t1 = (*(u32 *)((u8 *)p0 + 0xc0) + 0x1);
    *(u32 *)((u8 *)p0 + 0xc0) = t1;
    s32 t2 = *(u32 *)((u8 *)p0 + 0xa4);
    if (t1 == t2) {
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
    }
    return 1;
}
