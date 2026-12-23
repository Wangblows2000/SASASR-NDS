/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_HashString();
s32 strlen();
s32 AudioUtil_StrNCpy();

s32 iSAL1_Item_SetName(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        *(u8 *)((u8 *)p0 + 0x4) = 0;
        *(u32 *)((u8 *)p0 + 0x24) = 0;
    } else {
        s32 t0 = Audio_HashString(p1);
        *(u32 *)((u8 *)p0 + 0x24) = t0;
        strlen(p1);
        AudioUtil_StrNCpy(((u8 *)p0 + 0x4), p1, 0x1f);
    }
    return 0;
}

#pragma thumb reset
