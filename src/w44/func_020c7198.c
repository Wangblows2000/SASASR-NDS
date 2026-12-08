#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void func_020c7198(void) {
    W44SndOut *d = &data_02126da0;
    if (d->active) {
        u32 old;
        func_020d90d8(d->chMask, d->capMask, d->alarm >= 0 ? 1 << d->alarm : 0, 0);
        old = func_020d95f0();
        func_020d94a4(1);
        func_020d95ac(old);
    }
}

#pragma thumb reset
