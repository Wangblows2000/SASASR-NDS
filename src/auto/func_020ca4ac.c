/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d87bc();
extern u8 data_02129240[];
void func_020ca4d0();
s32 func_020d886c();

void func_020ca4ac(void) {
    func_020d87bc();
    *(u32 *)data_02129240 = 0;
    *(u32 *)((u8 *)data_02129240 + 0x4) = 0;
    func_020d886c(0xe, (u32)func_020ca4d0);
    *(u32 *)((u8 *)data_02129240 + 0x8) = 0;
}

#pragma thumb reset
