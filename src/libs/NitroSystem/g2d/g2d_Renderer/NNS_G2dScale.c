// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0212513c-0x0212514c
#include <nitro/types.h>

#pragma thumb on

struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
};

struct UnkEnt_021251cc {
    u16 unk0;
    u16 order;
    u16 state;
    u16 unk6;
};

extern "C" {
/*
 * Separate variables that share one .bss base register, not one struct: the alias analysis treats
 * them one by one, which decides the store order around both NNSi_G2dMtxConcat32 calls. CodeWarrior sorts
 * them by size. Files that only read them declare currentMtxCachePos_ as a 16-byte struct.
 */
u16 currentMtxCachePos_;          /* stack top */
u16 groupID_;          /* next affine order */
u32 bDonotUseSRTransform;          /* translation only */
void *pCurrentInstance_;        /* current renderer */
u32 stackPos_;          /* current matrix index */

extern u16 firstSRTransformedMtxIdx_;
extern UnkEnt_021251cc mtxStateStack_[];
extern UnkMtx_021252cc mtxStack_[];
extern UnkMtx_021252cc mtxStackFor2DHW_[];

void NNSi_G2dMtxConcat32(const UnkMtx_021252cc *a, const UnkMtx_021252cc *b, UnkMtx_021252cc *out);
s32 FX_Inv(s32 x);
void NNS_G2dScale(s32 sx, s32 sy, s32 sz);
}

static inline void SetScale(UnkMtx_021252cc *m, s32 sx, s32 sy) {
    m->a = sx;
    m->b = 0;
    m->c = 0;
    m->d = sy;
    m->tx = 0;
    m->ty = 0;
}

static inline void SetInvScale(UnkMtx_021252cc *m, s32 sx, s32 sy) {
    m->a = FX_Inv(sx);
    m->b = 0;
    m->c = 0;
    m->d = FX_Inv(sy);
    m->tx = 0;
    m->ty = 0;
}

static inline BOOL IsMarked(void) {
    return (BOOL)((!bDonotUseSRTransform && firstSRTransformedMtxIdx_ != 0xfffe) ? TRUE : FALSE);
}

static inline void MarkAffine(void) {
    if (!IsMarked()) {
        firstSRTransformedMtxIdx_ = stackPos_;
    }
}

static inline void RequestAffine(void) {
    UnkEnt_021251cc *e = &mtxStateStack_[(u16)stackPos_];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->order = groupID_++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

void NNS_G2dScale(s32 sx, s32 sy, s32 sz) {
    UnkMtx_021252cc m;

    SetScale(&m, sx, sy);
    NNSi_G2dMtxConcat32(&m, &mtxStack_[stackPos_], &mtxStack_[stackPos_]);
    SetInvScale(&m, sx, sy);
    NNSi_G2dMtxConcat32(&m, &mtxStackFor2DHW_[stackPos_], &mtxStackFor2DHW_[stackPos_]);
    MarkAffine();
    RequestAffine();
}

#pragma thumb reset
