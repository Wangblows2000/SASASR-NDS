#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);
BOOL func_0209195c(void);
BOOL func_02099ce4(void);

BOOL func_02099cf4(void) {
    if (func_020996c0()->unk7D4 == 0) {
        return FALSE;
    }
    if (func_0209195c() &&
        (func_020996c0()->unk15 == 1 || func_020996c0()->unk15 == 3 || func_020996c0()->unk15 == 2) &&
        !func_02099ce4()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
