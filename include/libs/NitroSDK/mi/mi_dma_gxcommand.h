#ifndef LIBS_NITROSDK_MI_MI_DMA_GXCOMMAND_H
#define LIBS_NITROSDK_MI_MI_DMA_GXCOMMAND_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/mb_common.h"

typedef struct MIi_GXDmaParams MIi_GXDmaParams;

typedef void (*GxDmaCb_w48)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

extern MIi_GXDmaParams sDmaParams_mi_dma_gxcommand;

void MI_SendGXCommand(u32 ch, const void *src, u32 size);
void MI_SendGXCommandAsync(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg);
void MIi_FIFOCallback(void);
void MIi_DMACallback(void);
void MI_SendGXCommandAsyncFast(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg);
void MIi_DMAFastCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_DMA_GXCOMMAND_H */
