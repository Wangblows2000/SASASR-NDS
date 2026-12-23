#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_atanidx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

u16 FX_Atan2Idx(fx32 y, fx32 x) {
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
                base = 0x4000;
                add = FALSE;
            } else {
                return 0x2000;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                num = x;
                x = y;
                base = 0x4000;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0x8000;
                add = FALSE;
            } else {
                return 0x6000;
            }
        } else {
            return 0x4000;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                num = y;
                base = -0x8000;
                add = TRUE;
            } else if (x < y) {
                num = x;
                x = y;
                base = -0x4000;
                add = FALSE;
            } else {
                return 0xa000;
            }
        } else if (x > 0) {
            if (x < y) {
                num = x;
                x = y;
                base = -0x4000;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0;
                add = FALSE;
            } else {
                return 0xe000;
            }
        } else {
            return 0xc000;
        }
    } else {
        if (x >= 0) {
            return 0;
        }
        return 0x8000;
    }
    if (x == 0) {
        return 0;
    }
    if (add) {
        return (u16)(base + FX_AtanIdxTable_[((fx32 (*)(fx32, fx32))FX_Div)(num, x) >> 5]);
    } else {
        return (u16)(base - FX_AtanIdxTable_[((fx32 (*)(fx32, fx32))FX_Div)(num, x) >> 5]);
    }
}

#pragma thumb reset
