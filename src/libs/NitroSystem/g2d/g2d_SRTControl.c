#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_SRTControl.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on
void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *p, u16 c, u16 d) {
    if (p->type == 1) {
        p->srtAffineFlags |= 8;
        p->transX = c;
        p->transY = d;
    }
}

void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *p, u16 e) {
    if (p->type == 1) {
        p->srtAffineFlags |= 4;
        p->rotZ = e;
    }
}

void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *p, s32 a, s32 b) {
    if (p->type == 1) {
        p->srtAffineFlags |= 2;
        p->scaleX = a;
        p->scaleY = b;
    }
}

void NNSi_G2dSrtcInitControl(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    ((s32 (*)())NNSi_G2dSrtcSetInitialValue)(p0, p1);
}

void NNSi_G2dSrtcSetInitialValue(u8 *p0) {
    MIi_CpuClear16(0, ((u8 *)p0 + 0x4), 0x18);
    *(u32 *)((u8 *)p0 + 0x4) = 0x1000;
    *(u32 *)((u8 *)p0 + 0x8) = 0x1000;
}

#pragma thumb reset

