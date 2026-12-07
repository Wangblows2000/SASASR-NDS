/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();
s32 func_02066eb8();

s32 func_02064ed8(void) {
    s32 t0 = func_02063c1c(data_02118bec);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4);
        if (t1 == 0x52545854) {
            s32 t2 = func_02066eb8(t0, 0x52545854, t1);
            return t2;
        }
    }
    return 0;
}

#pragma thumb reset
