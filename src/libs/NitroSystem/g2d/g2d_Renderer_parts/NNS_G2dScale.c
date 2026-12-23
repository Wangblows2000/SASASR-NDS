// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0212513c-0x0212514c
#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2di_Mtx32.h"

#pragma thumb on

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

}

static inline void SetScale(MtxFx32 *m, s32 sx, s32 sy) {
    m->_00 = sx;
    m->_01 = 0;
    m->_10 = 0;
    m->_11 = sy;
    m->_20 = 0;
    m->_21 = 0;
}

static inline void SetInvScale(MtxFx32 *m, s32 sx, s32 sy) {
    m->_00 = ((s32 (*)(s32))FX_Inv)(sx);
    m->_01 = 0;
    m->_10 = 0;
    m->_11 = ((s32 (*)(s32))FX_Inv)(sy);
    m->_20 = 0;
    m->_21 = 0;
}

static inline BOOL IsMarked(void) {
    return (BOOL)((!bDonotUseSRTransform && (*(u16 *)&firstSRTransformedMtxIdx_) != 0xfffe) ? TRUE : FALSE);
}

static inline void MarkAffine(void) {
    if (!IsMarked()) {
        (*(u16 *)&firstSRTransformedMtxIdx_) = stackPos_;
    }
}

static inline void RequestAffine(void) {
    MtxStateEntry *e = &mtxStateStack_[(u16)stackPos_];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->groupID = groupID_++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

void NNS_G2dScale(s32 sx, s32 sy, s32 sz) {
    MtxFx32 m;

    SetScale(&m, sx, sy);
    ((void (*)(const MtxFx32 *, const MtxFx32 *, MtxFx32 *))NNSi_G2dMtxConcat32)(&m, &mtxStack_[stackPos_], &mtxStack_[stackPos_]);
    SetInvScale(&m, sx, sy);
    ((void (*)(const MtxFx32 *, const MtxFx32 *, MtxFx32 *))NNSi_G2dMtxConcat32)(&m, &mtxStackFor2DHW_[stackPos_], &mtxStackFor2DHW_[stackPos_]);
    MarkAffine();
    RequestAffine();
}

#pragma thumb reset
