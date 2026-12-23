/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFSi_ReadSequence();

void WFSi_ChildEventCallback(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) == 0xa) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0xa68);
        if (t0 != 0) {
            WFSi_ReadSequence(p0, p1, t0);
        }
    }
}

#pragma thumb reset
