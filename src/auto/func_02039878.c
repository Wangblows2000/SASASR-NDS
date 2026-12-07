/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0188[];
s32 func_02039c78();

void func_02039878(void) {
    func_02039c78(*(u32 *)data_027e0188);
}

#pragma thumb reset
