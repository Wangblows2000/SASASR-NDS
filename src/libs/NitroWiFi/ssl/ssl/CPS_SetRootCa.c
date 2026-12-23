/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];

void CPS_SetRootCa(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0xc);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x814) = p0;
            *(u32 *)((u8 *)t1 + 0x818) = p1;
        }
    }
}

#pragma thumb reset
