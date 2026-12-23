/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WM_SetPortCallback();

s32 WM_EndDataSharing(s32 p0) {
    if ((s32)p0 == 0) {
        return 6;
    }
    if (*(u16 *)((u8 *)p0 + 0x80e) == 0) {
        return 3;
    }
    WM_SetPortCallback(*(u16 *)((u8 *)p0 + 0x816), 0, 0);
    *(u16 *)((u8 *)p0 + 0x80e) = 0;
    *(u16 *)((u8 *)p0 + 0x81c) = 0;
    return 0;
}

#pragma thumb reset
