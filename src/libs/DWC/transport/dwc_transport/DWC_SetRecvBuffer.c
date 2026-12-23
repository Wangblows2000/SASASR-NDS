/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetTransConnection();
s32 DWCi_GetRecvState();

s32 DWC_SetRecvBuffer(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_GetTransConnection();
    s32 t1 = DWCi_GetRecvState(p0);
    if (t1 == 2) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x4) = p1;
    *(u32 *)((u8 *)t0 + 0x8) = p2;
    *(u8 *)((u8 *)t0 + 0x1d) = 1;
    *(u32 *)((u8 *)t0 + 0x10) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
    return 1;
}

#pragma thumb reset
