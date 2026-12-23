#ifndef LIBS_NITROSDK_PXI_PXI_FIFO_H
#define LIBS_NITROSDK_PXI_PXI_FIFO_H

#include <nitro/types.h>
#include "base.h"

#define PXI_FIFO_TAG_OS        12

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

#ifdef __cplusplus
extern "C" {
#endif

extern u16 FifoCtrlInit;
extern PxiCb FifoRecvCallbackTable[32];

void PXI_InitFifo(void);
void PXI_SetFifoRecvCallback(u32 tag, PxiCb cb);
BOOL PXI_IsCallbackReady(u32 tag, u32 proc);
s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL err);
void PXIi_HandlerRecvFifoNotEmpty(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_PXI_PXI_FIFO_H */
