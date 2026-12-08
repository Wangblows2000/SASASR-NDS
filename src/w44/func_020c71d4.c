#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void func_020d5074(u32 val, void *dst, u32 size);
void func_020d752c(void *p, u32 size);
void func_020d90bc(u32 chMask, u32 a, u32 alarmMask, u32 b);

void func_020c71d4(void) {
    W44SndOut *d = &data_02126da0;
    if (d->active) {
        u32 alarmMask = 0;
        d->pos = 0;
        func_020d5074(0, d->buf0, d->bufSize);
        func_020d5074(0, d->buf1, d->bufSize);
        func_020d752c(d->buf0, d->bufSize);
        func_020d752c(d->buf1, d->bufSize);
        if (d->alarm >= 0) {
            alarmMask = 1 << d->alarm;
        }
        func_020d90bc(d->chMask, d->capMask, alarmMask, 0);
    }
}

#pragma thumb reset
