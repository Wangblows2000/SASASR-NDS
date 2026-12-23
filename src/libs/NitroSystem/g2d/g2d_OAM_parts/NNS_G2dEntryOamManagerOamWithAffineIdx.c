// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_OAM.h"

#pragma thumb on
#pragma opt_propagation off

extern "C" UnkMgr_0212417c_NNS_G2dEntryOamManagerOamWithAffineIdx oamCache_[];

static inline UnkOam_020c1788 *GetOamBuf(u32 idx) {
    return oamCache_[idx].oam;
}

static inline BOOL IsValid(NNSG2dOamManagerInstance *c) {
    return c->manageAreaOam.currentIdx <= c->manageAreaOam.toIdx + 1 && c->manageAreaOam.fromIdx <= c->manageAreaOam.toIdx;
}

static inline u16 GetCapacity(NNSG2dOamManagerInstance *c) {
    if (IsValid(c)) {
        return c->manageAreaOam.toIdx - c->manageAreaOam.currentIdx + 1;
    }
    return 0;
}

static inline BOOL HasSpace(NNSG2dOamManagerInstance *c, u16 n) {
    if (GetCapacity(c) >= n) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" BOOL NNS_G2dEntryOamManagerOamWithAffineIdx(NNSG2dOamManagerInstance *c, const UnkOam_020c1788 *src, u16 affine) {
    BOOL ok = HasSpace(c, 1);
    if (ok) {
        UnkOam_020c1788 *buf = GetOamBuf(c->type);
        UnkOam_020c1788 *dst;
        dst = &buf[*(volatile u16 *)&c->manageAreaOam.currentIdx];
        dst->attr0 = src->attr0;
        dst->attr1 = src->attr1;
        dst->attr2 = src->attr2;
        if (affine != 0xfffe && (dst->rsMode & 1)) {
            dst->attr01 = (dst->attr01 & 0xc1ffffff) | (((u32)affine << 27) >> 2);
        }
        c->manageAreaOam.currentIdx++;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
