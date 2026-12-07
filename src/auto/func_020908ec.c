/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02090bd8();
extern u8 data_02120450[];

s32 func_020908ec(void) {
    s32 t0 = func_02090bd8();
    if (t0 != 0) {
        *(u32 *)((u8 *)*(u32 *)data_02120450 + 0x4) = 1;
        *(u32 *)((u8 *)*(u32 *)data_02120450 + 0x30) = 0;
        return 1;
    }
    return 0;
}

#pragma thumb reset
