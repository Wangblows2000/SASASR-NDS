/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0098[];
s32 func_02039220();

s32 func_02031e20(void) {
    func_02039220(*(u32 *)data_027e0098);
    return 1;
}

#pragma thumb reset
