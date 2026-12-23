// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_CellAnimation.h"
#include "libs/NitroSystem/g2d/g2d_Animation.h"
#include "libs/NitroSystem/g2d/g2d_CellTransferManager.h"
#include "libs/NitroSystem/g2d/g2d_NOB_load.h"
#include "libs/NitroSystem/g2d/g2d_SRTControl.h"

typedef struct UnkFrame_020c1e20 UnkFrame_020c1e20;

struct UnkFrame_020c1e20 {
    u16 idx;
    u16 rot;
    union {
        struct {
            s32 sx;
            s32 sy;
        };
        struct {
            s16 px;
            s16 py;
        };
    };
    s16 tx;
    s16 ty;
};

#pragma thumb on

static inline BOOL HasPltt(NNSG2dCellDataBank *bank) {
    return bank->pVramTransferData != 0;
}

static inline BOOL IsValidHandle(UnkStruct_020c1e20 *o) {
    return o->handle != -1;
}

void ApplyCurrentAnimResult_(UnkStruct_020c1e20 *o) {
    UnkFrame_020c1e20 *f;
    NNSG2dCellDataBank *bank;
    u8 type;
    if (o->hdr->num == 0) {
        return;
    }
    f = (UnkFrame_020c1e20 *)NNS_G2dGetAnimCtrlCurrentElement((u8 *)o);
    bank = o->bank;
    o->cell = NNS_G2dGetCellDataByIdx((UnkStruct_020c120c *)bank, f->idx);
    type = o->seq->type;
    NNSi_G2dSrtcInitControl(o->trans, 1);
    if (type != 0) {
        if (type == 2) {
            ((void (*)(void *, s32, s32))NNSi_G2dSrtcSetTrans)(o->trans, f->px, f->py);
        } else {
            NNSi_G2dSrtcSetSRTScale((NNSG2dSRTControl *)o->trans, f->sx, f->sy);
            NNSi_G2dSrtcSetSRTRotZ((NNSG2dSRTControl *)o->trans, f->rot);
            ((void (*)(void *, s32, s32))NNSi_G2dSrtcSetTrans)(o->trans, f->tx, f->ty);
        }
    }
    if (HasPltt(bank) && IsValidHandle(o)) {
        NNSG2dCellVramTransferData *e = &bank->pVramTransferData->pCellTransferDataArray[f->idx];
        NNS_G2dSetCellTransferStateRequested(*(volatile s32 *)&o->handle, e->srcDataOffset, e->szByte);
    }
}

void NNS_G2dInitCellAnimation(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x38) = -1;
    *(u32 *)((u8 *)p0 + 0x34) = p2;
    NNSi_G2dSrtcInitControl(((u8 *)p0 + 0x3c), 1);
    NNS_G2dInitAnimCtrl(p0);
    NNS_G2dSetCellAnimationSequence((s32)p0, p1);
}

void NNS_G2dSetCellAnimationSequence(s32 p0, s32 p1) {
    NNS_G2dBindAnimCtrl((u8 *)p0, p1);
    ApplyCurrentAnimResult_((UnkStruct_020c1e20 *)p0);
}

void NNS_G2dTickCellAnimation(s32 p0, s32 p1) {
    s32 t0 = NNS_G2dTickAnimCtrl((NNSG2dAnimController *)p0, p1);
    if (t0 != 0) {
        ApplyCurrentAnimResult_((UnkStruct_020c1e20 *)p0);
    }
}

void NNS_G2dSetCellAnimationCurrentFrame(s32 p0, s32 p1) {
    s32 t0 = NNS_G2dSetAnimCtrlCurrentFrame((u8 *)p0, p1);
    if (t0 != 0) {
        ApplyCurrentAnimResult_((UnkStruct_020c1e20 *)p0);
    }
}

void NNS_G2dRestartCellAnimation(u8 *p0) {
    NNS_G2dResetAnimCtrlState((NNSG2dAnimController *)p0);
    *(u32 *)((u8 *)p0 + 0xc) = 1;
    ApplyCurrentAnimResult_((UnkStruct_020c1e20 *)p0);
}

void NNS_G2dSetCellAnimationSpeed(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x14) = p1;
}

#pragma thumb reset

