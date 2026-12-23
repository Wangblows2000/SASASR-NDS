#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_020c42d4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_020c42d4;

typedef struct UnkRnd_020c42d4 {
    u8 pad0[0x2c];
    const UnkMtx_020c42d4 *cur;
    u32 unk30;
    s32 z;
    u8 pad38[8];
    s32 m[4][3];
} UnkRnd_020c42d4;

extern UnkRnd_020c42d4 *pTheInstance_;

void NNS_G2dSetRndCoreCurrentMtx3D(const UnkMtx_020c42d4 *mtx) {
    UnkRnd_020c42d4 *r = pTheInstance_;
    r->cur = mtx;
    r->m[0][0] = mtx->a;
    r->m[0][1] = mtx->b;
    r->m[0][2] = 0;
    r->m[1][0] = mtx->c;
    r->m[1][1] = mtx->d;
    r->m[1][2] = 0;
    r->m[2][0] = 0;
    r->m[2][1] = 0;
    r->m[2][2] = 0x1000;
    r->m[3][0] = mtx->tx;
    r->m[3][1] = mtx->ty;
    r->m[3][2] = r->z;
}

#pragma thumb reset
