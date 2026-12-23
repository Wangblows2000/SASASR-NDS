#include <nitro/types.h>
#include "libs/NitroSDK/os/os_vram_address.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 OS_IsOnVram(s32 p0) {
    if ((u32)(s32)p0 >= (u32)0x5000000) {
        if ((u32)(s32)p0 < (u32)0x7000800) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
