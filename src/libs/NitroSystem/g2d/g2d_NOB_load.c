#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NOB_load.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"

typedef struct UnkStruct_020c122c_E UnkStruct_020c122c_E;

struct UnkStruct_020c122c_E {
    u32 unk0;
    u32 unk4;
};

#pragma thumb on

static inline void *PtrAdd(u32 p, u32 n) {
    return (void *)(p + n);
}

void *GetPtrOamArrayHead_(const NNSG2dCellDataBank *p) {
    if (p->cellBankAttr & 1) {
        return PtrAdd((u32)p->pCellDataArrayHead, p->numCells * 16);
    } else {
        return PtrAdd((u32)p->pCellDataArrayHead, p->numCells * 8);
    }
}

void UnPackExtendedData_(s32 p0) {
    NNSi_G2dUnpackUserExCellAttrBank((NNSG2dUserExCellAttrBank *)((u8 *)p0 + 0x8));
}

s32 NNS_G2dGetUnpackedCellBank(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x4345424b);
    if (t0 != 0) {
        NNS_G2dUnpackNCE((NNSG2dCellDataBank *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

void *NNS_G2dGetCellDataByIdx(UnkStruct_020c120c *p, u32 i) {
    if (i >= p->count) return 0;
    if (p->flags & 1) return p->data + i * 16;
    return p->data + i * 8;
}

static inline UnkStruct_020c122c_E *Unpack(UnkStruct_020c122c_E *p) {
    p->unk4 += (u32)p;
    return p;
}

void NNS_G2dUnpackNCE(NNSG2dCellDataBank *s) {
    u32 base;
    u16 i;
    (*(u32 *)&s->pCellDataArrayHead) += (u32)s;
    base = (u32)GetPtrOamArrayHead_(s);
    for (i = 0; i < s->numCells; i++) {
        UnkStruct_020c122c_E *e = NNS_G2dGetCellDataByIdx((UnkStruct_020c120c *)s, i);
        e->unk4 += base;
    }
    if (s->pVramTransferData != 0) {
        s->pVramTransferData = (NNSG2dVramTransferData *)((u32)s->pVramTransferData + (u32)s);
        s->pVramTransferData = (NNSG2dVramTransferData *)Unpack((UnkStruct_020c122c_E *)s->pVramTransferData);
    }
    if ((u32)s->pExtendedData != 0) {
        (*(u32 *)&s->pExtendedData) += (u32)s;
        UnPackExtendedData_((u32)s->pExtendedData);
    }
}

#pragma thumb reset

