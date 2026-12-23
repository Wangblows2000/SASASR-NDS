#ifndef LIBS_NITROSYSTEM_G2D_G2D_PALETTETABLE_H
#define LIBS_NITROSYSTEM_G2D_G2D_PALETTETABLE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void NNS_G2dInitializePaletteTable(u16 *p);
void NNS_G2dSetPaletteTableValue(s32 p0, s32 p1, s32 p2);
s32 NNS_G2dGetPaletteTableValue(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_PALETTETABLE_H */
