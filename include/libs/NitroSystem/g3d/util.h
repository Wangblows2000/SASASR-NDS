#ifndef LIBS_NITROSYSTEM_G3D_UTIL_H
#define LIBS_NITROSYSTEM_G3D_UTIL_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void NNS_G3dInit(void);
BOOL NNS_G3dResDefaultSetup(u32 *res);
void NNS_G3dResDefaultRelease(u32 *res);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G3D_UTIL_H */
