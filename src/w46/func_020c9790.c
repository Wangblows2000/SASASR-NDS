#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

void func_020d6e5c(void *thread, u32 prio);
void func_020d6da8(void *thread);
void func_020c9880(UnkCard_02128940 *c);

BOOL func_020c9790(void (*task)(UnkCard_02128940 *), BOOL async) {
    UnkCard_02128940 *c = &data_02128940;
    if (async) {
        func_020d6e5c(c->thread, c->prio);
        c->task = task;
        c->flags |= 8;
        func_020d6da8(c->thread);
    } else {
        task(c);
        func_020c9880(c);
    }
    if (async) {
        return TRUE;
    }
    return *c->cmd == 0;
}

#pragma thumb reset
