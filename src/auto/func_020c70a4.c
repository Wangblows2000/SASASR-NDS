/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126d58[];
extern u8 data_02126da0[];

void func_020c70a4(void) {
    *(u32 *)data_02126d58 = 0;
    *(u32 *)data_02126da0 = 0;
}

#pragma thumb reset
