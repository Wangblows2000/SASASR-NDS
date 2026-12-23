#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_021252cc;

typedef struct UnkRenderer_020c2908 {
    u8 pad0[0x7c];
    u32 flags;
} UnkRenderer_020c2908;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2908 *rnd;
    s32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_021251cc {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkStruct_021251cc;

extern UnkStruct_0212513c currentMtxCachePos_;
extern UnkMtx_021252cc mtxStack_[];
extern UnkMtx_021252cc mtxStackFor2DHW_[];
extern u32 fxZStack_[];
extern UnkStruct_021251cc mtxStateStack_[];

static inline void PushMtx(void) {
    BOOL ok = TRUE;
    s32 next = currentMtxCachePos_.idx + 1;
    if (next >= 32) {
        ok = FALSE;
    }
    if (ok) {
        if (currentMtxCachePos_.flag) {
            s32 cur = *(volatile s32 *)&currentMtxCachePos_.idx;
            mtxStack_[next].tx = mtxStack_[cur].tx;
            mtxStack_[next].ty = mtxStack_[cur].ty;
            fxZStack_[next] = fxZStack_[cur];
        } else {
            s32 cur = *(volatile s32 *)&currentMtxCachePos_.idx;
            mtxStack_[next] = mtxStack_[cur];
            mtxStackFor2DHW_[next] = mtxStackFor2DHW_[cur];
            fxZStack_[next] = fxZStack_[cur];
        }
        currentMtxCachePos_.idx = next;
    }
}

void NNS_G2dPushMtx(void) {
    if (!(currentMtxCachePos_.rnd->flags & 1)) {
        u16 prev = currentMtxCachePos_.idx;
        PushMtx();
        mtxStateStack_[(u16)currentMtxCachePos_.idx] = mtxStateStack_[prev];
        if (mtxStateStack_[prev].state == 1) {
            mtxStateStack_[(u16)currentMtxCachePos_.idx].state = 2;
        } else {
            mtxStateStack_[(u16)currentMtxCachePos_.idx].state = mtxStateStack_[prev].state;
        }
    } else {
        PushMtx();
    }
}

#pragma thumb reset
