/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();

void DWCi_Http_FreeBuffer(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0x1014);
    u32 t1 = *(u32 *)p1;
    if (t1 != 0) {
        ((s32 (*)())t0)(0, t1, 0, t0);
    }
    MI_CpuFill8(p1, 0, 0x10);
}

#pragma thumb reset
