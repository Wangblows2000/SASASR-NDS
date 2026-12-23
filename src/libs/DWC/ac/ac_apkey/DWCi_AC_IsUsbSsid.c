/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c0a8[];
s32 memcmp();

s32 DWCi_AC_IsUsbSsid(s32 p0) {
    s32 t0 = memcmp(p0, data_0210c0a8, 8);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
