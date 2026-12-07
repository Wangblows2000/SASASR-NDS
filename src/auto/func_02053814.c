/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_020153dc();

void func_02053814(void) {
    func_020153dc((*(u32 *)data_027e0064 + 0x26c), 0x43533350);
}

#pragma thumb reset
