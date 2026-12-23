#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g2d/g2d_OamSoftwareSpriteDraw.h"
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"

typedef struct UnkStruct_02113a38_DrawCellAnimationImpl_ UnkStruct_02113a38_DrawCellAnimationImpl_;
typedef struct UnkStruct_0212513c_DrawCellAnimationImpl_ UnkStruct_0212513c_DrawCellAnimationImpl_;
typedef struct W43Renderer_NNS_G2dInitRenderer W43Renderer_NNS_G2dInitRenderer;
typedef struct W43RndCb_NNS_G2dInitRenderer W43RndCb_NNS_G2dInitRenderer;
typedef struct W43RndState_NNS_G2dInitRenderer W43RndState_NNS_G2dInitRenderer;

struct UnkStruct_02113a38_DrawCellAnimationImpl_ {
    u32 unk0;
    u32 palOverride;
};

struct UnkStruct_0212513c_DrawCellAnimationImpl_ {
    u32 unk0;
    u32 flag;
    void *rnd;
    u32 idx;
};

struct W43RndCb_NNS_G2dInitRenderer {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, W43Mtx22 *m, struct W43RndCb_NNS_G2dInitRenderer *cb);
    void (*end)(void *r, struct W43RndCb_NNS_G2dInitRenderer *cb, u32 p, W43Mtx22 *m);
    void (*draw)(void *r, struct W43RndCb_NNS_G2dInitRenderer *cb, u32 p, W43Mtx22 *m);
};

struct W43Renderer_NNS_G2dInitRenderer {
    u8 pad0[0x74];
    W43RndCb_NNS_G2dInitRenderer *cb;
};

struct W43RndState_NNS_G2dInitRenderer {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer_NNS_G2dInitRenderer *rnd;
    u32 idx;
};

#pragma thumb on

static inline u32 HasPal(UnkStruct_020c260c *o) { return o->pal != 0xffffffff; }

static inline void DrawCell(UnkStruct_020c260c *o, void *cell) {
    if (HasPal(o)) {
        (*(UnkStruct_02113a38_DrawCellAnimationImpl_ *)&firstSRTransformedMtxIdx_).palOverride = o->pal;
        DrawCellImpl_(cell);
        (*(UnkStruct_02113a38_DrawCellAnimationImpl_ *)&firstSRTransformedMtxIdx_).palOverride = 0xffffffff;
    } else {
        DrawCellImpl_(cell);
    }
}

void DrawCellAnimationImpl_(UnkStruct_020c260c *o) {
    void *cell = o->cell;
    if (o->flags == 0) {
        DrawCell(o, cell);
        return;
    }
    NNS_G2dPushMtx();
    if (o->flags & 8) {
        s32 x;
        s32 y;
        y = o->y;
        x = o->x;
        if (NNS_G2dIsRndCoreFlipH((*(UnkStruct_0212513c_DrawCellAnimationImpl_ *)&currentMtxCachePos_).rnd)) {
            x = -x;
        }
        if (NNS_G2dIsRndCoreFlipV((*(UnkStruct_0212513c_DrawCellAnimationImpl_ *)&currentMtxCachePos_).rnd)) {
            y = -y;
        }
        NNS_G2dTranslate(x << 12, y << 12, 0);
    }
    if (o->flags & 4) {
        NNS_G2dRotZ(FX_SinCosTable_[(o->rot >> 4) * 2], FX_SinCosTable_[(o->rot >> 4) * 2 + 1]);
    }
    if (o->flags & 2) {
        NNS_G2dScale(o->sx, o->sy, 0x1000);
    }
    DrawCell(o, cell);
    ((void (*)(u32))NNS_G2dPopMtx)(1);
}

void NNS_G2dInitRenderer(NNSG2dRendererInstance *o) {
    int i;
    NNS_G2dInitRndCore((u8 *)o);
    o->spriteZoffsetStep = 0;
    o->overwriteEnableFlag = 0;
    o->overwritePriority = 0;
    o->overwritePlttNo = 0;
    o->overwriteObjMode = 0;
    o->overwriteMosaicFlag = 0;
    o->pTargetSurfaceList = 0;
    o->pCurrentSurface = 0;
    o->pPaletteTbl = 0;
    o->opzHint = 0;
    o->overwritePlttNoOffset = 0;
    (*(W43RndState_NNS_G2dInitRenderer *)&currentMtxCachePos_).idx = 0;
    *(u16 *)&firstSRTransformedMtxIdx_ = 0xfffe;
    for (i = 0; i < 32; i++) {
        MIi_CpuClearFast(-1, ((u8 *)mtxCacheBuffer_) + i * 32 + 0x10, 0x10);
    }
    (*(W43RndState_NNS_G2dInitRenderer *)&currentMtxCachePos_).stackTop = 0;
    (*(W43RndState_NNS_G2dInitRenderer *)&currentMtxCachePos_).count = 0;
    MIi_CpuClearFast(0, mtxStateStack_, 0x100);
    (*(W43RndState_NNS_G2dInitRenderer *)&currentMtxCachePos_).flag = 0;
}

void NNS_G2dAddRendererTargetSurface(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x30) = *(u32 *)((u8 *)p0 + 0x70);
    *(u32 *)((u8 *)p0 + 0x70) = (u32)p1;
}

void NNS_G2dInitRenderSurface(u8 *p0) {
    MIi_CpuClear16(0, p0, 0x48);
    *(u32 *)((u8 *)p0 + 0x10) = 1;
    *(u32 *)((u8 *)p0 + 0x14) = 3;
    *(u32 *)((u8 *)p0 + 0x18) = (u32)RndCoreCBFuncBeforeCell_;
    *(u32 *)((u8 *)p0 + 0x1c) = (u32)RndCoreCBFuncAfterCell_;
    *(u32 *)((u8 *)p0 + 0x20) = (u32)RndCoreCBFuncBeforeOBJ_;
    *(u32 *)((u8 *)p0 + 0x24) = (u32)RndCoreCBFuncAfterOBJ_;
}

void NNS_G2dBeginRendering(W43Renderer *r) {
    int i;
    (*(W43RndState *)&currentMtxCachePos_).rnd = r;
    (*(W43RndState *)&currentMtxCachePos_).idx = 0;
    *(u16 *)&firstSRTransformedMtxIdx_ = 0xfffe;
    for (i = 0; i < (*(W43RndState *)&currentMtxCachePos_).stackTop; i++) {
        MIi_CpuClearFast(-1, ((u8 *)mtxCacheBuffer_) + i * 32 + 0x10, 0x10);
    }
    (*(W43RndState *)&currentMtxCachePos_).stackTop = 0;
    (*(W43RndState *)&currentMtxCachePos_).count = 0;
    MIi_CpuClearFast(0, mtxStateStack_, 0x100);
    DSGE(0x04000444, 0);
    DSGE(0x04000454, 0);
    NNSi_G2dIdentity();
}

void NNS_G2dEndRendering(void) {
    DSGE(0x4000448, 1);
    s32 t0 = *(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x7c);
    if (t1 != 0) {
        if ((1 & t1) != 0) {
            *(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x4) = 0;
        }
        if ((2 & t1) != 0) {
            *(u32 *)((u8 *)t0 + 0x74) = 0;
            ((s32 (*)())NNS_G2dRndCoreEndRendering)(t0, 0);
        }
        *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x7c) = 0;
    }
    *(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) = 0;
}

void NNS_G2dDrawCell(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x80);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())NNSi_G2dGetOamSoftEmuAutoZOffsetStep)(p0, t0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(1);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(*(u32 *)(*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x80));
        DrawCellImpl_((const void *)p0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(t1);
        NNSi_G2dResetOamSoftEmuAutoZOffset();
        return;
    }
    DrawCellImpl_((const void *)p0);
}

void NNS_G2dDrawCellAnimation(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x80);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())NNSi_G2dGetOamSoftEmuAutoZOffsetStep)(p0, t0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(1);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(*(u32 *)(*(u32 *)((u8 *)((u8 *)&currentMtxCachePos_) + 0x8) + 0x80));
        DrawCellAnimationImpl_((UnkStruct_020c260c *)p0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(t1);
        NNSi_G2dResetOamSoftEmuAutoZOffset();
        return;
    }
    DrawCellAnimationImpl_((UnkStruct_020c260c *)p0);
}

#pragma thumb reset

