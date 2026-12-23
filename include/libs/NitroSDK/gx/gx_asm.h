#ifndef LIBS_NITROSDK_GX_GX_ASM_H
#define LIBS_NITROSDK_GX_GX_ASM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void GX_SendFifo48B(const void *src, volatile void *dst);
void GX_SendFifo64B(const u32 *src, volatile u32 *fifo);
void GX_SendFifo128B(const void *src, volatile void *dst);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_ASM_H */
