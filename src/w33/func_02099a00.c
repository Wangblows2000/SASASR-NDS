#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);

W33Ent *func_02099a00(u8 aid) {
    s32 i;
    for (i = 0; i < func_020996c0()->count; i++) {
        if (aid == func_020996c0()->tab[i].unk16) {
            return &func_020996c0()->tab[i];
        }
    }
    return NULL;
}

#pragma thumb reset
