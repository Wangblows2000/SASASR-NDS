/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_IsRunning(u8 *p0) {
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0xc))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0xc));
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
