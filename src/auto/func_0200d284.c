/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203f118();

s32 func_0200d284(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        func_0203f118(t0);
    }
    return (s32)p0;
}

#pragma thumb reset
