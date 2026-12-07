/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129984[];
s32 func_020d8410();

s32 func_020d78e4(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)data_02129984 + ((s32)p0 << 2));
    s32 t2 = *(u32 *)((u8 *)data_02129984 + ((s32)p0 << 2));
    *(u32 *)t2 = p1;
    func_020d8410(t0, t2, ((s32)p0 << 2));
    return t1;
}

#pragma thumb reset
