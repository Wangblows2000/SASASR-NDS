#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSystem/g2d/g2di_Mtx32.h"

typedef struct W43Renderer_NNS_G2dSetTrans W43Renderer_NNS_G2dSetTrans;
typedef struct W43Renderer_NNS_G2dTranslate W43Renderer_NNS_G2dTranslate;
typedef struct W43RndCb_NNS_G2dSetTrans W43RndCb_NNS_G2dSetTrans;
typedef struct W43RndCb_NNS_G2dTranslate W43RndCb_NNS_G2dTranslate;
typedef struct W43RndState_NNS_G2dSetTrans W43RndState_NNS_G2dSetTrans;
typedef struct W43RndState_NNS_G2dTranslate W43RndState_NNS_G2dTranslate;

struct W43RndCb_NNS_G2dSetTrans {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, MtxFx32 *m, struct W43RndCb_NNS_G2dSetTrans *cb);
    void (*end)(void *r, struct W43RndCb_NNS_G2dSetTrans *cb, u32 p, MtxFx32 *m);
    void (*draw)(void *r, struct W43RndCb_NNS_G2dSetTrans *cb, u32 p, MtxFx32 *m);
};

struct W43Renderer_NNS_G2dSetTrans {
    u8 pad0[0x74];
    W43RndCb_NNS_G2dSetTrans *cb;
};

struct W43RndState_NNS_G2dSetTrans {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer_NNS_G2dSetTrans *rnd;
    u32 idx;
};

struct W43RndCb_NNS_G2dTranslate {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, MtxFx32 *m, struct W43RndCb_NNS_G2dTranslate *cb);
    void (*end)(void *r, struct W43RndCb_NNS_G2dTranslate *cb, u32 p, MtxFx32 *m);
    void (*draw)(void *r, struct W43RndCb_NNS_G2dTranslate *cb, u32 p, MtxFx32 *m);
};

struct W43Renderer_NNS_G2dTranslate {
    u8 pad0[0x74];
    W43RndCb_NNS_G2dTranslate *cb;
};

struct W43RndState_NNS_G2dTranslate {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer_NNS_G2dTranslate *rnd;
    u32 idx;
};

#pragma thumb on

void NNS_G2dTranslate(s32 x, s32 y, u32 z) {
    if ((*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).flag) {
        u32 idx = (*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx;
        mtxStack_[idx]._20 += x;
        mtxStack_[idx]._21 += y;
        fxZStack_[idx] += z;
    } else {
        MtxFx32 m;
        m._00 = 0x1000;
        m._01 = 0;
        m._10 = 0;
        m._11 = 0x1000;
        m._21 = y;
        m._20 = x;
        ((void (*)(const MtxFx32 *, const MtxFx32 *, MtxFx32 *))NNSi_G2dMtxConcat32)(&m, &mtxStack_[(*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx], &mtxStack_[(*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx]);
        ((void (*)(const MtxFx32 *, const MtxFx32 *, MtxFx32 *))NNSi_G2dMtxConcat32)(&m, &mtxStackFor2DHW_[(*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx], &mtxStackFor2DHW_[(*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx]);
        fxZStack_[(*(W43RndState_NNS_G2dTranslate *)&currentMtxCachePos_).idx] += z;
    }
}

void NNS_G2dSetTrans(s32 tx, s32 ty, u32 z) {
    u32 idx = (*(W43RndState_NNS_G2dSetTrans *)&currentMtxCachePos_).idx;
    mtxStack_[idx]._20 = tx;
    mtxStack_[idx]._21 = ty;
    if (!(*(W43RndState_NNS_G2dSetTrans *)&currentMtxCachePos_).flag) {
        mtxStackFor2DHW_[idx]._20 = tx;
        mtxStackFor2DHW_[idx]._21 = ty;
    }
    fxZStack_[idx] = z;
}

#pragma thumb reset

