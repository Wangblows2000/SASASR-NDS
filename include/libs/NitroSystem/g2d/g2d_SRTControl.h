#ifndef LIBS_NITROSYSTEM_G2D_G2D_SRTCONTROL_H
#define LIBS_NITROSYSTEM_G2D_G2D_SRTCONTROL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct NNSG2dSRTControl NNSG2dSRTControl;

typedef enum NNSG2dSRTControlType {
    NNS_G2D_SRTCONTROLTYPE_INVALID = 0,
    NNS_G2D_SRTCONTROLTYPE_SRT = 1
} NNSG2dSRTControlType;

struct NNSG2dSRTControl {
    /* 000 */ NNSG2dSRTControlType type;
    /* 004 */ fx32 scaleX;  /* 1000 after init */
    /* 008 */ fx32 scaleY;
    /* 00c */ s16 transX;
    /* 00e */ s16 transY;
    /* 010 */ u16 rotZ;
    /* 012 */ u16 srtAffineFlags;  /* which values were set */
    /* 014 */ u32 unk_14[2];  /* cleared by NNSi_G2dSrtcSetInitialValue, no other use seen */
};

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *p, u16 c, u16 d);
void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *p, u16 e);
void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *p, s32 a, s32 b);
void NNSi_G2dSrtcInitControl(u8 *p0, s32 p1);
void NNSi_G2dSrtcSetInitialValue(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_SRTCONTROL_H */
