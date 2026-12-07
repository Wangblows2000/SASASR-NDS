/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b74[];

s32 func_0205deb4(void) {
    s32 t0 = *(u32 *)((u8 *)data_02118b74 + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x2c))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x2c));
        return t1;
    }
    return 1;
}

#pragma thumb reset
