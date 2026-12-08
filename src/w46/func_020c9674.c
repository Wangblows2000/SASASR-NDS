#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d86f4(void);
void func_020d6d60(void *q);

void func_020c9674(s32 id, s32 mode) {
    UnkCard_02128940 *c = &data_02128940;
    u32 en = func_020d83fc();
    if (c->lockId != id || c->lockCount == 0) {
        func_020d86f4();
    } else {
        if (c->lockMode != mode) {
            func_020d86f4();
        }
        if (--c->lockCount == 0) {
            c->lockId = -3;
            c->lockMode = 0;
            func_020d6d60(c->queue);
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
