/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02065314();
s32 func_02065300();

void func_0206529c(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (*(u32 *)p1 == (s32)p0) {
        *(u32 *)p1 = t0;
    }
    *(u32 *)p0 = *(u32 *)((u8 *)t0 + 0x4);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x4);
    if (t1 != 0) {
        func_02065314((t1 + 0x8), p0);
    }
    func_02065300((t0 + 0x8), ((u8 *)p0 + 0x8));
    s32 t2 = (*(u32 *)((u8 *)p0 + 0x8) & ~1);
    if ((s32)p0 == *(u32 *)(*(u32 *)((u8 *)p0 + 0x8) & ~1)) {
        *(u32 *)t2 = t0;
    } else {
        *(u32 *)((u8 *)t2 + 0x4) = t0;
    }
    *(u32 *)((u8 *)t0 + 0x4) = (u32)p0;
    func_02065314(((u8 *)p0 + 0x8), t0);
}

#pragma thumb reset
