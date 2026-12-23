#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NAN_load.h"
#include "libs/NitroSystem/g2d/g2d_Animation.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"

typedef struct UnkStruct_020c10f8_E2 UnkStruct_020c10f8_E2;

struct UnkStruct_020c10f8_E2 {
    u16 n;
    u16 pad;
    u32 a;
    u32 *b;
};

#pragma thumb on

s32 GetUnpackedAnimBankImpl_(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x41424e4b);
    if (t0 != 0) {
        NNS_G2dUnpackNAN((NNSG2dAnimBankData *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

s32 NNS_G2dGetUnpackedAnimBank(s32 p0, u8 *p1) {
    return GetUnpackedAnimBankImpl_(p0, p1);
}

#pragma opt_dead_assignments off
#pragma opt_loop_invariants off

/* offset -> address: returns the field value rebased onto base */
static inline u32 Rebase(const u32 *f, u32 base) {
    return base + *f;
}

void NNS_G2dUnpackNAN(NNSG2dAnimBankData *h) {
    NNSG2dAnimSequenceData *tab;
    u32 b8;
    u16 i;
    u16 j;
    u8 *bc;

    tab = (NNSG2dAnimSequenceData *)((u32)h->pSequenceArrayHead + (u32)h);
    h->pSequenceArrayHead = tab;
    b8 = (u32)h->pFrameArrayHead + (u32)h;
    (*(u32 *)&h->pFrameArrayHead) = b8;
    bc = (u8 *)(h->pAnimContents + (u32)h);
    h->pAnimContents = bc;
    for (i = 0; i < h->numSequences; i++) {
        tab[i].pAnmFrameArray = (NNSG2dAnimFrameData *)(b8 + (u32)tab[i].pAnmFrameArray);
        for (j = 0; j < tab[i].numFrames; j++) {
            (*(u32 *)&tab[i].pAnmFrameArray[j].pContent) = Rebase(&(*(u32 *)&tab[i].pAnmFrameArray[j].pContent), (u32)bc);
        }
    }
    if ((u32)h->pExtendedData != 0) {
        NNSG2dUserExAnimAttrBank *q;
        u8 *p;
        u32 k;
        u32 m;
        UnkStruct_020c10f8_E2 *e;
        p = (u8 *)((u32)h->pExtendedData + (u32)h);
        q = (NNSG2dUserExAnimAttrBank *)(p + 8);
        (*(u32 *)&h->pExtendedData) = (u32)p;
        q->pAnmSeqAttrArray = (NNSG2dUserExAnimSequenceAttr *)((u32)q->pAnmSeqAttrArray + (u32)q);
        for (k = 0; k < q->numSequences; k++) {
            e = (UnkStruct_020c10f8_E2 *)&q->pAnmSeqAttrArray[k];
            e->a += (u32)q;
            e->b = (u32 *)((u32)e->b + (u32)q);
            for (m = 0; m < e->n; m++) {
                e->b[m] += (u32)q;
            }
        }
    }
}

#pragma thumb reset
#pragma opt_dead_assignments reset
#pragma opt_loop_invariants reset

#pragma thumb on

s32 NNS_G2dGetAnimSequenceByIdx(u8 *p0, s32 p1) {
    if ((u32)*(u16 *)p0 > (u32)(s32)p1) {
        return (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 << 4));
    }
    return 0;
}

#pragma thumb reset

