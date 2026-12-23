/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWFSiWork[];
s32 WFSi_GetParentPacketSize();

s32 WFS_GetPacketSize(void) {
    s32 t0 = *(u32 *)((u8 *)sWFSiWork + 0x28);
    if (t0 != 0) {
        s32 t1 = WFSi_GetParentPacketSize(t0);
        return t1;
    }
    return 0;
}

#pragma thumb reset
