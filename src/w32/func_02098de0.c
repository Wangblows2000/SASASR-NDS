#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_02093f80(s32 code, s32 err);

BOOL func_02098de0(BOOL ok) {
    if (ok) {
        return TRUE;
    }
    if (func_020996c0()->unk15 != 3) {
        func_020996c0()->unk5F9++;
    }
    if (func_020996c0()->unk15 == 3 || func_020996c0()->unk798 != 0 || func_020996c0()->unk5F9 >= 5) {
        func_02093f80(6, -20 - 86400);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
