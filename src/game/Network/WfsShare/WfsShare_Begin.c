/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Terminate();
s32 UiFile_SetUseLargeReadBuffer();

void WfsShare_Begin(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        OS_Terminate(t0);
    }
    *(u8 *)((u8 *)p0 + 0x16) = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 1;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    if ((s32)p1 == 0) {
        UiFile_SetUseLargeReadBuffer(1, 0);
    }
}

#pragma thumb reset
