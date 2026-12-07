/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d60[];

s32 func_0209be4c(void) {
    return *(u32 *)((u8 *)data_02120d60 + 0x4);
}

#pragma thumb reset
