/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020de61c();
extern u8 data_0212b748[];
s32 func_020daba4();
extern u8 data_0212b750[];

void func_020de5e8(void) {
    *(u32 *)((u8 *)data_0212b748 + 0x8) = (u32)func_020de61c;
    *(u32 *)((u8 *)data_0212b748 + 0xc) = 0;
    func_020daba4(data_0212b750, 0x3e8);
}

#pragma thumb reset
