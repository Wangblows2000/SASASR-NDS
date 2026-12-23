/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_SaveConnectedApType();
s32 DWCi_AC_SaveWepMode();

s32 DWCi_AC_SaveConnectedAp(s32 p0) {
    DWCi_AC_SaveConnectedApType(*(u8 *)((u8 *)p0 + 0xd0d));
    DWCi_AC_SaveWepMode(*(u8 *)((u8 *)p0 + 0xd0d));
    return 0x10;
}

#pragma thumb reset
