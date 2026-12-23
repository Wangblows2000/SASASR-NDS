#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkCb_020430ec)(void *, void *);

void *NetEventQueue_Peek(void *q);
void NetEventQueue_Remove(void *q, void *m);

void NetManager_DispatchEvents(u8 *o, void *ctx, UnkCb_020430ec cb)
{
    void *m;
    while ((m = NetEventQueue_Peek(o + 0x30)) != NULL) {
        if (cb != NULL) {
            cb(ctx, m);
        }
        NetEventQueue_Remove(o + 0x30, m);
    }
}

#pragma thumb reset
