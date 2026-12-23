/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_text[];

void DWCUtilText_RequestUpload(s32 p0) {
    s32 t0 = *(u32 *)sWork_util_text;
    if ((s32)p0 == (*(u32 *)sWork_util_text + 0x610)) {
        *(u8 *)((u8 *)t0 + 0x67c) = 1;
        return;
    }
    *(u8 *)((u8 *)t0 + 0x67d) = 1;
}

#pragma thumb reset
