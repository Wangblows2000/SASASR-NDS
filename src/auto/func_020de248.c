/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de234();
extern u8 data_0212b748[];
s32 func_020d74f4();

s32 func_020de248(void) {
    s32 t0 = func_020de234();
    s32 v1 = t0;
    if (t0 == 0) {
        func_020d74f4(*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212b748 + 0x4) + 0x4), 2);
        if ((u32)*(u16 *)*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212b748 + 0x4) + 0x4) <= (u32)1) {
            return 3;
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
