#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d60(void *q);

void func_020c9880(UnkCard_02128940 *c) {
    void (*cb)(void *) = c->cb;
    void *arg = c->cbArg;
    u32 en = func_020d83fc();
    c->flags &= ~0x4c;
    func_020d6d60(c->busyQueue);
    func_020d8410(en);
    if (cb != 0) {
        cb(arg);
    }
}

#pragma thumb reset
