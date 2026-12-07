/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

s32 func_0207f1b8(void) {
    s32 t0 = *(u8 *)data_0212028c;
    if (t0 == 6) {
        return 0x38;
    }
    if (t0 == 1) {
        if ((2 & ((u32)*(u32 *)((u8 *)data_0212028c + 0x8) >> 4)) == 0) {
            return 0x37;
        }
    }
    return ((u32)((t0 + 0x31) << 0x18) >> 0x18);
}

#pragma thumb reset
