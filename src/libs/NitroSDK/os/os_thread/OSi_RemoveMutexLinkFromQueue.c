/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_RemoveMutexLinkFromQueue(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        *(u32 *)p0 = t1;
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x14) = 0;
        } else {
            *(u32 *)((u8 *)p0 + 0x4) = 0;
        }
    }
    return t0;
}

#pragma thumb reset
