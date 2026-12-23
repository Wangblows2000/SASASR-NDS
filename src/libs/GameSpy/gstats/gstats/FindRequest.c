#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

s32 FindRequest(s32 a, s32 b, s32 c) {
    s32 i;
    W36GsEnt *e;
    if (sState_gstats.list == 0) {
        return -1;
    }
    for (i = 0; i < ArrayLength(sState_gstats.list); i++) {
        e = ArrayNth(sState_gstats.list, i);
        if (e->a == a && e->b == b && e->c == c) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
