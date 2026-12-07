/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203d2ec();

void func_02009530(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x24);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
    }
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0xc))(*(u32 *)((u8 *)p0 + 0x20), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0xc));
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            func_0203d2ec(t2);
        }
    }
}

#pragma thumb reset
