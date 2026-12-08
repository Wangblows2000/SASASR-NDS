#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_0209195c(void);

BOOL func_02099660(void) {
    if (func_0209195c()) {
        if (func_020996c0()->unk61C == 0xd || func_020996c0()->unk61C == 0x16) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
