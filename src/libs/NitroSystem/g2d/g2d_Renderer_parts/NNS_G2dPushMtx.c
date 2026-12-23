#include <nitro/types.h>
#include "base.h"

typedef struct MtxFx32 MtxFx32;
typedef struct MtxStateEntry MtxStateEntry;
typedef struct UnkRenderer_020c2908 UnkRenderer_020c2908;
typedef struct UnkStruct_0212513c_NNS_G2dPushMtx UnkStruct_0212513c_NNS_G2dPushMtx;

typedef s32 fx32;

struct MtxFx32 {
    /* 000 */ fx32 _00;
    /* 004 */ fx32 _01;
    /* 008 */ fx32 _10;
    /* 00c */ fx32 _11;
    /* 010 */ fx32 _20;
    /* 014 */ fx32 _21;
};

struct MtxStateEntry {
    /* 000 */ u16 mtxCacheIdx;  /* index in mtxCacheBuffer_ */
    /* 002 */ u16 groupID;  /* levels with one id share a cache */
    /* 004 */ u16 state;  /* MtxState */
    /* 006 */ u16 pad_06;
};

struct UnkRenderer_020c2908 {
    u8 pad0[0x7c];
    u32 flags;
};

struct UnkStruct_0212513c_NNS_G2dPushMtx {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2908 *rnd;
    s32 idx;
};

#pragma thumb on

extern UnkStruct_0212513c_NNS_G2dPushMtx currentMtxCachePos_;
extern MtxFx32 mtxStack_[];
extern MtxFx32 mtxStackFor2DHW_[];
extern u32 fxZStack_[];
extern MtxStateEntry mtxStateStack_[];

static inline void PushMtx(void) {
    BOOL ok = TRUE;
    s32 next = currentMtxCachePos_.idx + 1;
    if (next >= 32) {
        ok = FALSE;
    }
    if (ok) {
        if (currentMtxCachePos_.flag) {
            s32 cur = *(volatile s32 *)&currentMtxCachePos_.idx;
            mtxStack_[next]._20 = mtxStack_[cur]._20;
            mtxStack_[next]._21 = mtxStack_[cur]._21;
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
