/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];
extern u8 data_02128e40[];
s32 OS_WakeupThreadDirect();

void CARDi_OnFifoRecv(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 == 0xb) {
        if ((s32)p2 != 0) {
            s32 t0 = (*(u32 *)((u8 *)cardi_common + 0x4) & ~0x20);
            *(u32 *)((u8 *)cardi_common + 0x4) = t0;
            OS_WakeupThreadDirect(*(u32 *)((u8 *)data_02128e40 + 0x1c), cardi_common, t0);
        }
    }
}

#pragma thumb reset
