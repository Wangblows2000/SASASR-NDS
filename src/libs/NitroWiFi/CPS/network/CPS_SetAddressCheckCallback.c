/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wfailed[];

void CPS_SetAddressCheckCallback(s32 p0) {
    *(u32 *)((u8 *)wfailed + 0x48) = p0;
}

#pragma thumb reset
