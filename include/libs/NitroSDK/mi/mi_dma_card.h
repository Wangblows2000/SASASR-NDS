#ifndef LIBS_NITROSDK_MI_MI_DMA_CARD_H
#define LIBS_NITROSDK_MI_MI_DMA_CARD_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MIi_CardDmaCopy32(u32 ch, u32 src, u32 dest, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_DMA_CARD_H */
