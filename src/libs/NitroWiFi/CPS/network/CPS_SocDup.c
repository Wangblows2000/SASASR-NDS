/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];

void CPS_SocDup(s32 p0) {
    *(u32 *)((u8 *)p0 + 0xa4) = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
}

#pragma thumb reset
