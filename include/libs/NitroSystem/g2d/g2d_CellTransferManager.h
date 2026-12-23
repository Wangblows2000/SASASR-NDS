#ifndef LIBS_NITROSYSTEM_G2D_G2D_CELLTRANSFERMANAGER_H
#define LIBS_NITROSYSTEM_G2D_G2D_CELLTRANSFERMANAGER_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sState_g2d_CellTransferManager[];

s32 NNSi_G2dGetCellTransferState(s32 p0);
void NNS_G2dSetCellTransferStateRequested(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_CELLTRANSFERMANAGER_H */
