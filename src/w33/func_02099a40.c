#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);

u8 func_02099a40(void) {
    u8 aid;
    s32 i;
    if (func_020996c0()->count == 32) {
        return 0xff;
    }
    for (aid = 0; aid < 32; aid++) {
        for (i = 0; i < func_020996c0()->count; i++) {
            if (aid == func_020996c0()->tab[i].unk16) {
                break;
            }
        }
        if (i == func_020996c0()->count) {
            return aid;
        }
    }
    return 0xff;
}

#pragma thumb reset
