#include <nitro/types.h>
#include <w43/animctrl.h>

#pragma thumb on

void func_020c1484(W43AnimCtrl *c);

void func_020c15b0(W43AnimCtrl *c) {
    BOOL fwd = c->speed > 0;
    if (c->reverse ^ fwd) {
        c->cur = &c->seq->frames[c->seq->loopStart];
    } else {
        c->cur = c->seq->frames + c->seq->numFrames - 1;
    }
    c->start = c->cur;
    c->time = 0;
    func_020c1484(c);
}

#pragma thumb reset
