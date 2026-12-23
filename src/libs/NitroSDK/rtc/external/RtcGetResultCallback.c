/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInitialized_rtc_external[];

void RtcGetResultCallback(s32 p0) {
    *(u32 *)((u8 *)sInitialized_rtc_external + 0x24) = p0;
}

#pragma thumb reset
