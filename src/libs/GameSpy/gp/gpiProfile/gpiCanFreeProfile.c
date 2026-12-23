/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gpiCanFreeProfile(u8 *p0) {
    if ((s32)p0 != 0) {
        if (*(u32 *)((u8 *)p0 + 0x10) == 0) {
            if (*(u32 *)((u8 *)p0 + 0x8) == 0) {
                if (*(u32 *)((u8 *)p0 + 0xc) == 0) {
                    if (*(u32 *)((u8 *)p0 + 0x1c) == 0) {
                        if (*(u32 *)((u8 *)p0 + 0x14) == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
