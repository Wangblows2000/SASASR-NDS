/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205b8d4();

s32 func_0205bf00(s32 p0) {
    s32 t0 = func_0205b8d4();
    if (t0 != 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x40))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x40));
        return 0;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x40))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x40));
        return 0;
    }
    return 1;
}

#pragma thumb reset
