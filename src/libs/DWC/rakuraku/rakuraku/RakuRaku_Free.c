/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRakuRaku[];

void RakuRaku_Free(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)sRakuRaku + 0xc))(p0, *(u32 *)((u8 *)sRakuRaku + 0xc));
}

#pragma thumb reset
