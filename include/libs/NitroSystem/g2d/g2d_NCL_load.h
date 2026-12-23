#ifndef LIBS_NITROSYSTEM_G2D_G2D_NCL_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_NCL_LOAD_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 NNS_G2dGetUnpackedPaletteData(s32 p0, u8 *p1);
s32 NNS_G2dGetUnpackedPaletteCompressInfo(s32 p0, u8 *p1);
void NNSi_G2dUnpackNCLCmpInfo(u8 *p0);
void NNS_G2dUnpackNCL(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_NCL_LOAD_H */
