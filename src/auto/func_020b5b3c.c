/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b84[];
extern u8 data_02121bb4[];
s32 func_020d5174();
extern u8 data_02121b90[];
s32 func_020d72a0();

void func_020b5b3c(void) {
    if (*(u8 *)data_02121b84 == 0) {
        *(u8 *)data_02121b84 = 1;
        *(u16 *)((u8 *)data_02121b84 + 0x24) = 0;
        func_020d5174(data_02121bb4, 0, 6);
        *(u32 *)((u8 *)data_02121b84 + 0x8) = 0;
        *(u32 *)((u8 *)data_02121b84 + 0x4) = 0;
        func_020d72a0(data_02121b90);
    }
}

#pragma thumb reset
