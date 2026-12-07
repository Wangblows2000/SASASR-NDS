/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b74[];

s32 func_0205e328(void) {
    s32 t0 = *(u32 *)((u8 *)data_02118b74 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    return (t0 + 0x60);
}

#pragma thumb reset
