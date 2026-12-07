/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b74[];
s32 func_0205e33c();

s32 func_0205e194(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02118b74 + 0x4);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = func_0205e33c(p0, t0);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x38))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x38));
    }
    return 1;
}

#pragma thumb reset
