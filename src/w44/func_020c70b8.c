#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void func_020c9428(W44Fader *f);
BOOL func_020c9438(W44Fader *f);
s32 func_020c9408(W44Fader *f);
void func_020c7108(void);
void func_020d9184(u32 mask, u32 vol, s32 shift);

void func_020c70b8(void) {
    W44SndOut *d = &data_02126da0;
    if (d->active && d->mode == 0) {
        W44Fader *f = &d->fader;
        s32 v;
        func_020c9428(f);
        if (d->autoStop && func_020c9438(f)) {
            func_020c7108();
            return;
        }
        v = func_020c9408(f) >> 8;
        if (v != d->curVol) {
            func_020d9184(d->chMask, v, 0);
            d->curVol = v;
        }
    }
}

#pragma thumb reset
