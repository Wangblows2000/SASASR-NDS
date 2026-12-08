#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);

BOOL func_020c981c(UnkCard_02128940 *c, BOOL set, void (*cb)(void *), void *arg) {
    u32 en = func_020d83fc();
    while (c->flags & 4) {
        func_020d6d2c(c->busyQueue);
    }
    if (set) {
        c->flags |= 4;
        c->cb = cb;
        c->cbArg = arg;
    }
    func_020d8410(en);
    return *c->cmd == 0;
}

#pragma thumb reset
