#ifndef LIBS_NITROSYSTEM_G3D_GLBSTATE_H
#define LIBS_NITROSYSTEM_G3D_GLBSTATE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 NNS_G3dGlb[];

void NNS_G3dGlbInit(void);
void NNS_G3dGlbGetViewPort(u32 *a, u32 *b, u32 *c, u32 *d);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G3D_GLBSTATE_H */
