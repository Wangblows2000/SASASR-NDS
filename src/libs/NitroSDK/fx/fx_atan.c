#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_atan.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

s16 FX_Atan2(fx32 y, fx32 x) {
    fx32 num;
    s32 base;
    BOOL add;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                num = y;
                base = 0;
                add = TRUE;
            } else if (x < y) {
                num = x;
                x = y;
                base = 0x1922;
                add = FALSE;
            } else {
                return 0xc91;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                num = x;
                x = y;
                base = 0x1922;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0x3244;
                add = FALSE;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                num = y;
                base = -0x3244;
                add = TRUE;
            } else if (x < y) {
                num = x;
                x = y;
                base = -0x1922;
                add = FALSE;
            } else {
                return -0x25b3;
            }
        } else if (x > 0) {
            if (x < y) {
                num = x;
                x = y;
                base = -0x1922;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0;
                add = FALSE;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (x >= 0) {
            return 0;
        }
        return 0x3244;
    }
    if (x == 0) {
        return 0;
    }
    if (add) {
        return (s16)(base + FX_AtanTable_[((fx32 (*)(fx32, fx32))FX_Div)(num, x) >> 5]);
    } else {
        return (s16)(base - FX_AtanTable_[((fx32 (*)(fx32, fx32))FX_Div)(num, x) >> 5]);
    }
}

#pragma thumb reset
