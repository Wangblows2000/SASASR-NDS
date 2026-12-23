#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Animation.h"
#include "libs/MSL/common/arith.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

static inline u32 GetPlayMode(NNSG2dAnimController *c) {
    if (c->overriddenPlayMode != 0) {
        return c->overriddenPlayMode;
    }
    return c->pAnimSequence->playMode;
}

static inline BOOL IsLoopMode(NNSG2dAnimController *c) {
    u32 mode = GetPlayMode(c);
    return mode == 2 || mode == 4;
}

static inline void OnSeqEnd(NNSG2dAnimController *c) {
    if (c->callbackFunctor.type == 1) {
        c->callbackFunctor.pFunc(c->callbackFunctor.param, c->currentTime);
    }
    if (!IsLoopMode(c)) {
        c->bActive = FALSE;
    } else {
        NNS_G2dResetAnimCtrlState(c);
    }
}

void SequenceEdgeHandle_(NNSG2dAnimController *c) {
    switch (GetPlayMode(c)) {
    case 3:
    case 4:
        c->bReverse ^= 1;
        if (c->pCurrent <= c->pAnimSequence->pAnmFrameArray + c->pAnimSequence->loopStartFrameIdx - 1) {
            OnSeqEnd(c);
        }
        break;
    default:
        OnSeqEnd(c);
        break;
    }
    {
        NNSG2dAnimSequenceData *seq = (NNSG2dAnimSequenceData *)c->pAnimSequence;
        NNSG2dAnimFrameData *cur = c->pCurrent;
        u32 n = *(volatile u16 *)&seq->numFrames;
        if (cur > seq->pAnmFrameArray + n - 1) {
            c->pCurrent = seq->pAnmFrameArray + n - 1;
        } else if (cur < seq->pAnmFrameArray) {
            c->pCurrent = seq->pAnmFrameArray;
        }
    }
}

s32 SetAnimCtrlCurrentFrameImpl_(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if ((u32)(s32)p1 < (u32)*(u16 *)*(u32 *)((u8 *)p0 + 0x1c)) {
        s32 t1 = (*(u32 *)((u8 *)t0 + 0xc) + ((s32)p1 << 3));
        *(u32 *)p0 = t1;
        if (*(u16 *)((u8 *)t1 + 0x4) != 0) {
            *(u32 *)((u8 *)p0 + 0x4) = t1;
        }
        return 1;
    }
    return 0;
}

s32 NNS_G2dGetAnimCtrlCurrentElement(u8 *p0) {
    return *(u32 *)*(u32 *)((u8 *)p0 + 0x4);
}

static inline BOOL IsForward(NNSG2dAnimController *c) {
    return c->bReverse ^ (c->speed > 0);
}

static inline BOOL FrameDone(NNSG2dAnimController *c) {
    if (c->bActive != 0 && c->currentTime >= (c->pCurrent->frames << 12)) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL SeqDone(NNSG2dAnimController *c) {
    NNSG2dAnimFrameData *cur = c->pCurrent;
    if (IsForward(c)) {
        if (cur >= c->pAnimSequence->pAnmFrameArray + c->pAnimSequence->numFrames) return TRUE;
        else return FALSE;
    } else {
        if (cur <= c->pAnimSequence->pAnmFrameArray + c->pAnimSequence->loopStartFrameIdx - 1) return TRUE;
        else return FALSE;
    }
}

BOOL NNS_G2dTickAnimCtrl(NNSG2dAnimController *c, fx32 frames) {
    BOOL changed = FALSE;
    if (c->bActive != TRUE) {
        return changed;
    }
    c->currentTime += abs(FX_Mul(c->speed, frames));
    while (FrameDone(c)) {
        changed = TRUE;
        c->currentTime -= c->pCurrent->frames << 12;
        if (IsForward(c)) {
            c->pCurrent++;
        } else {
            c->pCurrent--;
        }
        if (SeqDone(c)) {
            SequenceEdgeHandle_(c);
        }
        if (c->pCurrent->frames != 0) {
            c->pActiveCurrent = c->pCurrent;
        }
        if (c->callbackFunctor.type != 0) {
            u16 idx = ((u32)c->pCurrent - (u32)c->pAnimSequence->pAnmFrameArray) >> 3;
            switch (*(volatile u32 *)&c->callbackFunctor.type) {
            case 2:
                if (idx == c->callbackFunctor.frameIdx) {
                    c->callbackFunctor.pFunc(c->callbackFunctor.param, idx);
                }
                break;
            case 3:
                c->callbackFunctor.pFunc(c->callbackFunctor.param, idx);
                break;
            }
        }
    }
    return changed;
}

s32 NNS_G2dSetAnimCtrlCurrentFrame(u8 *p0) {
    s32 t0 = ((s32 (*)())SetAnimCtrlCurrentFrameImpl_)();
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    return t0;
}

void NNS_G2dInitAnimCtrl(u8 *p0) {
    NNS_G2dInitAnimCallBackFunctor(((u8 *)p0 + 0x20));
    *(u32 *)((u8 *)p0 + 0xc) = 1;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0x1000;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
}

void NNS_G2dInitAnimCallBackFunctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xc) = 0;
}

void NNS_G2dResetAnimCtrlState(NNSG2dAnimController *c) {
    BOOL fwd = c->speed > 0;
    if (c->bReverse ^ fwd) {
        c->pCurrent = &c->pAnimSequence->pAnmFrameArray[c->pAnimSequence->loopStartFrameIdx];
    } else {
        c->pCurrent = c->pAnimSequence->pAnmFrameArray + c->pAnimSequence->numFrames - 1;
    }
    c->pActiveCurrent = c->pCurrent;
    c->currentTime = 0;
    ((void (*)(NNSG2dAnimController *))NNS_G2dTickAnimCtrl)(c);
}

void NNS_G2dBindAnimCtrl(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x1c) = p1;
    ((s32 (*)())NNS_G2dResetAnimCtrlState)(p0, p1);
}

#pragma thumb reset

