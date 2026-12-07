/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129708[];
s32 func_020d6be4();

void func_020d6bcc(void) {
    func_020d83fc();
    func_020d6be4(*(u32 *)((u8 *)data_02129708 + 0x20), 0);
}

#pragma thumb reset
