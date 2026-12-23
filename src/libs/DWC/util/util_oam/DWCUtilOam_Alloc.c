/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_oam[];
s32 DWCUtilStack_Pop();

void DWCUtilOam_Alloc(s32 p0) {
    DWCUtilStack_Pop(*(u32 *)((u8 *)(*(u32 *)sWork_util_oam + ((s32)p0 << 2)) + 0x800), (*(u32 *)sWork_util_oam + ((s32)p0 << 2)));
}

#pragma thumb reset
