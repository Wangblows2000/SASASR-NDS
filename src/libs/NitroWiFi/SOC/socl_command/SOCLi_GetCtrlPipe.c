/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_GetCtrlPipe(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xa0);
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = *(u32 *)((u8 *)p0 + 0xa4);
    }
    return v1;
}

#pragma thumb reset
