#ifndef LIBS_NITROSDK_GX_GX_G3_H
#define LIBS_NITROSDK_GX_GX_G3_H

#include <nitro/types.h>
#include "base.h"

typedef struct GXDLInfo GXDLInfo;


#ifdef __cplusplus
extern "C" {
#endif

void G3_BeginMakeDL(u8 *p0, s32 p1, s32 p2);
u32 G3_EndMakeDL(GXDLInfo *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_G3_H */
