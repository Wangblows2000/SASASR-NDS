/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_CalcUsbWepKey();

void DWCi_AC_MakeUsbWepKey(s32 p0) {
    DWCi_AC_CalcUsbWepKey(((u8 *)p0 + 0xc));
}

#pragma thumb reset
