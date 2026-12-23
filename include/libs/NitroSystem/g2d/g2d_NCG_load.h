#ifndef LIBS_NITROSYSTEM_G2D_G2D_NCG_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_NCG_LOAD_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 NNS_G2dGetUnpackedCharacterData(s32 p0, u8 *p1);
void NNS_G2dUnpackNCG(u8 *p0);
s32 NNS_G2dGetUnpackedBGCharacterData(s32 p0, u8 *p1);
void NNS_G2dUnpackBGNCG(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_NCG_LOAD_H */
