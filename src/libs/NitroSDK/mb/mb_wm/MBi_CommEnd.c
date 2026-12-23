/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mb_wm[];

void MBi_CommEnd(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0xc) + 0x50d) = 0;
    *(u16 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0x10) + 0x1316) = 0;
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0xc) + 0x51c);
    if (t0 != 0) {
        ((s32 (*)())t0)(0x11, p0, t0, sWork_mb_wm);
    }
}

#pragma thumb reset
