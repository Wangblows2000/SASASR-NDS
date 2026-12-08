#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void func_020d4244(void);

BOOL func_0208b97c(void) {
    u8 st = data_02120388->fa90;
    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        data_02120388->fa90 = 0x22;
        data_02120388->faac = 0;
        return TRUE;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && data_02120388->fa98 < 6) {
            return FALSE;
        }
        func_020d4244();
        data_02120388->fa90 = 0x10;
        data_02120388->faac = 2;
        return TRUE;
    }
    if (st == 9 || st == 10) {
        data_02120388->fa90 = 0x20;
        return TRUE;
    }
    if (st == 0xc) {
        data_02120388->fa90 = 0x22;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
