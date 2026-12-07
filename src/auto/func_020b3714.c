/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae60();
s32 func_0209af3c();
s32 func_020b36f0();

void func_020b3714(u8 *p0, s32 p1) {
    s32 t0 = func_0209ae60(*(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = *(u32 *)t0;
    ((s32 (*)())*(u32 *)((u8 *)p0 + 0x488))(p0, 2, *(u32 *)t0, *(u32 *)((u8 *)p0 + 0x494));
    func_0209af3c(*(u32 *)((u8 *)p0 + 0x4), p1);
    func_020b36f0(p0, t1);
}

#pragma thumb reset
