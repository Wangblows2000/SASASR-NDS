/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a3b4[];
extern u8 data_02118b74[];

s32 func_0205ded0(void) {
    *(u32 *)((u8 *)data_0210a3b4 + 0x8) = -1;
    *(u32 *)((u8 *)data_02118b74 + 0x18) = 0;
    *(u32 *)((u8 *)data_02118b74 + 0x28) = 0;
    s32 t0 = *(u32 *)((u8 *)data_02118b74 + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x40))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x40));
        return t1;
    }
    return 1;
}

#pragma thumb reset
