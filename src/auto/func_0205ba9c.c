/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020584a4();
s32 func_02058544();

s32 func_0205ba9c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x68);
    if (t0 == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0xd0) != 0) {
        return 1;
    }
    s32 t1 = func_020584a4(t0, ((u8 *)p0 + 0xd0));
    if (t1 != 0) {
        return 1;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 == 0) {
        return 1;
    }
    s32 t3 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x64))(t2, *(u32 *)((u8 *)p0 + 0x34));
    if (t3 != 0) {
        func_02058544(*(u32 *)((u8 *)p0 + 0x68), *(u32 *)((u8 *)p0 + 0xd0));
        *(u32 *)((u8 *)p0 + 0xd0) = 0;
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xd4) = 2;
    return 0;
}

#pragma thumb reset
