#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

typedef struct UnkEnt_021251cc {
    u16 unk0;
    u16 order;
    u16 state;
    u16 unk6;
} UnkEnt_021251cc;

extern W43Mtx22 mtxStackFor2DHW_[];
extern UnkEnt_021251cc mtxStateStack_[];
void NNSi_G2dMtxConcat32(const W43Mtx22 *a, const W43Mtx22 *b, W43Mtx22 *out);

static inline BOOL IsMarked(void) {
    return (BOOL)((!currentMtxCachePos_.flag && *(u16 *)&firstSRTransformedMtxIdx_ != 0xfffe) ? TRUE : FALSE);
}

void NNS_G2dRotZ(s32 sinv, s32 cosv) {
    W43Mtx22 m;
    UnkEnt_021251cc *e;
    u32 i;

    m.b = sinv;
    m.c = -sinv;
    m.tx = 0;
    m.ty = 0;
    /* index read before the diagonal stores; volatile keeps it there */
    i = *(volatile u32 *)&currentMtxCachePos_.idx;
    m.a = cosv;
    m.d = cosv;
    NNSi_G2dMtxConcat32(&m, &mtxStack_[i], &mtxStack_[i]);
    NNSi_G2dMtxConcat32(&m, &mtxStackFor2DHW_[currentMtxCachePos_.idx], &mtxStackFor2DHW_[currentMtxCachePos_.idx]);
    if (!IsMarked()) {
        *(u16 *)&firstSRTransformedMtxIdx_ = currentMtxCachePos_.idx;
    }
    e = &mtxStateStack_[(u16)currentMtxCachePos_.idx];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->order = currentMtxCachePos_.count++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

#pragma thumb reset
