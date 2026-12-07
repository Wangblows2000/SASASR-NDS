/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];
s32 func_0207d97c();

void func_0207d5bc(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)data_0212027c + 0x11f)) {
        func_0207d97c(p0, 1);
        func_0207d97c(*(s8 *)((u8 *)*(u32 *)data_0212027c + 0x11f), 0);
        *(u8 *)((u8 *)*(u32 *)data_0212027c + 0x11f) = p0;
    }
}

#pragma thumb reset
