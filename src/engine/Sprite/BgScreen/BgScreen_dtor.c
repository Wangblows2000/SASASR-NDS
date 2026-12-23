/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _ZdlPv();

s32 BgScreen_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        _ZdlPv(t0);
        *(u32 *)((u8 *)p0 + 0x8) = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
