/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsResetOccurred_os_pxi[];
s32 OS_Terminate();

void OSi_CommonCallback(s32 p0, s32 p1) {
    if (((u32)((0x7f00 & (s32)p1) << 8) >> 0x10) == 0x10) {
        *(u16 *)sIsResetOccurred_os_pxi = 1;
        return;
    }
    OS_Terminate(((u32)((0x7f00 & (s32)p1) << 8) >> 0x10), p1);
}

#pragma thumb reset
