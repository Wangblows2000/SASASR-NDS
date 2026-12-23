/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWFSiWork[];
s32 WFSi_SetParentPacketSize();

void WFS_SetPacketSize(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWFSiWork + 0x28);
    if (t0 != 0) {
        WFSi_SetParentPacketSize(t0, p0);
    }
}

#pragma thumb reset
