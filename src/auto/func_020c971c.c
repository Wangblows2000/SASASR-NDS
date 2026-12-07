/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021288e0[];
extern u8 data_02128940[];
s32 func_020d50b8();
s32 func_020d752c();
void func_020c9930();
s32 func_020d886c();

void func_020c971c(void) {
    *(u32 *)data_02128940 = (u32)data_021288e0;
    func_020d50b8(0, data_021288e0, 0x60);
    func_020d752c(data_021288e0, 0x60);
    func_020d886c(0xb, (u32)func_020c9930);
}

#pragma thumb reset
