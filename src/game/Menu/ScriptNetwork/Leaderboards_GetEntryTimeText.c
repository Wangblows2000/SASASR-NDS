#include <nitro/types.h>
#include "w13/ent40.h"
#pragma thumb on
char * Leaderboards_GetEntryTimeText(UnkObj40_w13 *o, u32 idx) {
    u8 k;
    UnkEnt40_w13 *e;
    if (idx >= 6) {
        return 0;
    }
    if (o->mode >= 3 || o->mode < 0) {
        return 0;
    }
    if (o->mode == 0) {
        e = &o->a[idx];
        return e->f1a;
    }
    if (o->mode == 1) {
        k = idx + o->page * 6;
        if (*(u8 *)&o->b[0].f30 == 0) {
            k++;
        }
        e = &o->b[k];
        return e->f1a;
    }
    if (o->mode == 2) {
        e = &o->c[idx];
        return e->f1a;
    }
    return 0;
}
#pragma thumb reset
