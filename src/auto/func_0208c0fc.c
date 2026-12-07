/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];
s32 func_020d5174();

void func_0208c0fc(void) {
    func_020d5174((*(u32 *)data_02120388 + 0x100), 0, 0x100);
    func_020d5174(*(u32 *)data_02120388, 0, 0x100);
    *(u32 *)((u8 *)*(u32 *)data_02120388 + 0xab0) = *(u32 *)data_02120388;
}

#pragma thumb reset
