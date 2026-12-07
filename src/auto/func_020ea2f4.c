/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021141a0[];

void func_020ea2f4(void) {
    ((s32 (*)())*(u32 *)data_021141a0)(*(u32 *)data_021141a0);
}

#pragma thumb reset
