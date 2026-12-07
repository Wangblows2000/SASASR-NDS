#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

s32 func_020565c8(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &data_02118b2c;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            return r->f8 - (r->fc - r->f4);
        }
    }
    return 0;
}

#pragma thumb reset
