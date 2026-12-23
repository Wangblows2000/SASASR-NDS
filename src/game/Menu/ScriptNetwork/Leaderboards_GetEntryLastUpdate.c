#include <nitro/types.h>
#include "w13/ent40.h"
#pragma thumb on
u32 Leaderboards_GetEntryLastUpdate(UnkObj40_w13 *o, u32 idx) {
    u8 k;
    if (idx >= 6) {
        return 0;
    }
    if (o->mode >= 3 || o->mode < 0) {
        return 0;
    }
    if (o->mode == 0) {
        return o->a[idx].f34;
    }
    if (o->mode == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&o->b[0].f30 == 0) {
            k++;
        }
        return o->b[k].f34;
    }
    if (o->mode == 2) {
        return o->c[idx].f34;
    }
    return 0;
}
#pragma thumb reset
