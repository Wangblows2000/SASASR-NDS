#ifndef LIBS_NITROSDK_CARD_CARD_DMA_H
#define LIBS_NITROSDK_CARD_CARD_DMA_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_020fe43c[];

void *CARDi_GetDmaInterface(u32 type);
void CARDi_InvalidateICache(s32 p0, s32 p1, s32 p2);
void CARDi_InvalidateDCache(u32 addr, u32 size, u32 limit);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_DMA_H */
