#include <nitro/types.h>
#include <w43/animctrl.h>

#pragma thumb on

void NNS_G2dResetAnimCtrlState(W43AnimCtrl *c);

static inline u32 GetPlayMode(W43AnimCtrl *c) {
    if (c->overridePlayMode != 0) {
        return c->overridePlayMode;
    }
    return c->seq->playMode;
}

static inline BOOL IsLoopMode(W43AnimCtrl *c) {
    u32 mode = GetPlayMode(c);
    return mode == 2 || mode == 4;
}

static inline void OnSeqEnd(W43AnimCtrl *c) {
    if (c->cbType == 1) {
        c->cbFunc(c->cbParam, c->time);
    }
    if (!IsLoopMode(c)) {
        c->active = FALSE;
    } else {
        NNS_G2dResetAnimCtrlState(c);
    }
}

void SequenceEdgeHandle_(W43AnimCtrl *c) {
    switch (GetPlayMode(c)) {
    case 3:
    case 4:
        c->reverse ^= 1;
        if (c->cur <= c->seq->frames + c->seq->loopStart - 1) {
            OnSeqEnd(c);
        }
        break;
    default:
        OnSeqEnd(c);
        break;
    }
    {
        W43AnimSeq *seq = c->seq;
        W43AnimFrame *cur = c->cur;
        u32 n = *(volatile u16 *)&seq->numFrames;
        if (cur > seq->frames + n - 1) {
            c->cur = seq->frames + n - 1;
        } else if (cur < seq->frames) {
            c->cur = seq->frames;
        }
    }
}

#pragma thumb reset
