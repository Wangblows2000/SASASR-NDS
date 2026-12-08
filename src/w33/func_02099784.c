#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);

BOOL func_02099784(W33Ent *e) {
    s32 i;
    if (func_020996c0()->count == 32) {
        return FALSE;
    }
    for (i = func_020996c0()->count; i > 0; i--) {
        func_020996c0()->tab[i] = func_020996c0()->tab[(u32)(i - 1)];
    }
    func_020996c0()->tab[0] = *e;
    func_020996c0()->count++;
    return TRUE;
}

#pragma thumb reset
