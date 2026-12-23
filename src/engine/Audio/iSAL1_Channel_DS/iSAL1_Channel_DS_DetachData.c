/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_DetachData();

s32 iSAL1_Channel_DS_DetachData(u8 *p0) {
    s32 t0 = iSAL1_Channel_DetachData();
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x7c) = 1;
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
