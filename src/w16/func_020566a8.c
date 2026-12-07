#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

BOOL func_020566a8(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &data_02118b2c;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            data_02118b2c.f14 = r;
            return FALSE;
        }
    }
    data_02118b2c.f14 = NULL;
    return TRUE;
}

#pragma thumb reset
