#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);

BOOL func_020998d8(u32 key) {
    s32 i;
    if (func_020996c0()->count == 0) {
        return FALSE;
    }
    for (i = 0; i < func_020996c0()->count; i++) {
        if (key == func_020996c0()->tab[i].unk0) {
            break;
        }
    }
    if (i == func_020996c0()->count) {
        return FALSE;
    }
    for (; i < func_020996c0()->count - 1; i++) {
        func_020996c0()->tab[i] = func_020996c0()->tab[(u32)(i + 1)];
    }
    func_020996c0()->count--;
    return TRUE;
}

#pragma thumb reset
