/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f6c();

s32 func_0202c57c(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0xba5) != 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x834) == 2) {
        s32 t0 = func_02043154(*(u32 *)data_027e018c);
        s32 t1 = func_02041f6c(t0, *(u32 *)((u8 *)p0 + 0xba0));
        s32 v2 = 1;
        if (t1 != 0) {
            v2 = 0;
        }
        *(u8 *)((u8 *)p0 + 0xba5) = v2;
        return *(u8 *)((u8 *)p0 + 0xba5);
    }
    return 0;
}

#pragma thumb reset
