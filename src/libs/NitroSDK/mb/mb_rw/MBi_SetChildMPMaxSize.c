/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPieceWork_mb_rw[];
s32 _s32_div_f();

void MBi_SetChildMPMaxSize(s32 p0) {
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x8) = (u32)((u8 *)p0 + -0x2);
    s32 t0 = _s32_div_f(0x1e, ((u8 *)p0 + -0x2));
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0xc) = t0;
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x10) = 0x1e;
}

#pragma thumb reset
