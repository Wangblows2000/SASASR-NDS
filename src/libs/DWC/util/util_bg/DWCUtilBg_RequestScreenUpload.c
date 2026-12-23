/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_bg[];

void DWCUtilBg_RequestScreenUpload(void) {
    *(u8 *)((u8 *)*(u32 *)sWork_util_bg + 0x604) = 1;
}

#pragma thumb reset
