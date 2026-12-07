/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021090cc[];
s32 func_02028d7c();

s32 func_020561fc(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 1) {
        func_02028d7c(data_021090cc, ((u8 *)p0 + 0x10));
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)((u8 *)p0 + 0x4);
    return 0;
}

#pragma thumb reset
