/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cfeb0();
extern u8 data_021294e8[];

void func_020cf44c(void) {
    s32 t0 = func_020cfeb0();
    *(u32 *)data_021294e8 = t0;
}

#pragma thumb reset
