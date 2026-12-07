/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212039c[];

s32 func_0208cc0c(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 1) {
        v0 = *(u32 *)data_0212039c;
    } else {
        v0 = (*(u32 *)data_0212039c + 0xc);
    }
    return *(u8 *)((u8 *)v0 + 0x9);
}

#pragma thumb reset
