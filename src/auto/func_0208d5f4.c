/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203a4[];
s32 func_020c0730();

void func_0208d5f4(void) {
    func_020c0730(*(u32 *)data_021203a4);
    *(u32 *)data_021203a4 = 0;
}

#pragma thumb reset
