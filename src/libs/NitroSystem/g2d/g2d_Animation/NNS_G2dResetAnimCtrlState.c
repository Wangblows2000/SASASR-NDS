#include <nitro/types.h>
#include <w43/animctrl.h>

#pragma thumb on

void NNS_G2dTickAnimCtrl(W43AnimCtrl *c);

void NNS_G2dResetAnimCtrlState(W43AnimCtrl *c) {
    BOOL fwd = c->speed > 0;
    if (c->reverse ^ fwd) {
        c->cur = &c->seq->frames[c->seq->loopStart];
    } else {
        c->cur = c->seq->frames + c->seq->numFrames - 1;
    }
    c->start = c->cur;
    c->time = 0;
    NNS_G2dTickAnimCtrl(c);
}

#pragma thumb reset
