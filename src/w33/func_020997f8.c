#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);

BOOL func_020997f8(W33Ent *e) {
    if (func_020996c0()->count == 32) {
        return FALSE;
    }
    func_020996c0()->tab[func_020996c0()->count] = *e;
    func_020996c0()->count++;
    return TRUE;
}

#pragma thumb reset
