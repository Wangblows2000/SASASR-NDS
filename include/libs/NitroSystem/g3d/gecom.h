#ifndef LIBS_NITROSYSTEM_G3D_GECOM_H
#define LIBS_NITROSYSTEM_G3D_GECOM_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG3dGeBuffer NNSG3dGeBuffer;

struct NNSG3dGeBuffer {
    /* 000 */ u32 idx;  /* words in use */
    /* 004 */ u32 data[192];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 NNS_G3dGeBuffer[];

void NNS_G3dGeFlushBuffer(void);
void NNS_G3dGeWaitSendDL(void);
void simpleUnlock_(u8 *p0);
void NNS_G3dGeUseFastDma(s32 p0);
void NNS_G3dGeSendDL(const u32 *src, u32 size);
void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G3D_GECOM_H */
