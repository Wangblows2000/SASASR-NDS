/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d64c0();
s32 func_020d649c();

void func_0208dccc(u8 *p0) {
    s32 t0 = func_020d64c0(1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
    s32 t1 = *(u32 *)p0;
    *(u32 *)*(u32 *)((u8 *)p0 + 0x4) = t1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    func_020d649c(t0, 0, t1);
}

#pragma thumb reset
