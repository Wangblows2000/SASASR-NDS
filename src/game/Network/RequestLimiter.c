#include <nitro/types.h>
#include "game/Network/RequestLimiter.h"

#pragma thumb on
RequestLimiter *RequestLimiter_ctor(RequestLimiter *p)
{
    u32 i;
    p->count = 0;
    for (i = 0; i < 10; i++)
        ((s32 *)&p->times)[i] = 0;
    return p;
}

BOOL RequestLimiter_TryAdd(RequestLimiter *o)
{
    u32 i;
    for (i = 0; i < 10; i++) {
        if (o->times[i] == 0) {
            o->times[i] = *(vu32 *)DSSHARED(0x02fffc3c);
            o->count++;
            return TRUE;
        }
    }
    return FALSE;
}

void RequestLimiter_RemoveExpired(RequestLimiter *o)
{
    u32 i;
    u32 now = *(vu32 *)DSSHARED(0x02fffc3c);
    for (i = 0; i < 10; i++) {
        if (o->times[i] != 0 && o->times[i] < (now < 0x4650 ? 0 : now - 0x4650)) {
            o->count--;
            o->times[i] = 0;
        }
    }
}

#pragma thumb reset

