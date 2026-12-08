#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_0208fd10(u8 a);

BOOL func_02097c0c(s32 v) {
    s32 i;
    s32 r;
    if (func_020996c0()->unk68C == 0) {
        return FALSE;
    }
    for (i = 0; i < func_020996c0()->unk6D4; i++) {
        r = func_0208fd10(func_020996c0()->unk694[(u32)i]);
        if (r > 0 && r == v) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
