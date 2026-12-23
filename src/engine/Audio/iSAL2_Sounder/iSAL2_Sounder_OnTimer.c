/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Sounder_OnTimer(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x34))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x34));
    return 0;
}

#pragma thumb reset
