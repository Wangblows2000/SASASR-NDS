#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern u8 data_021090cc[];
void func_02028d7c(void *p, char *name);

BOOL func_020564f4(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &data_02118b2c;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            if (r->loaded == 1) {
                func_02028d7c(data_021090cc, r->name);
                return TRUE;
            }
            r->fc = r->f4;
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
