#ifndef LIBS_NITROSDK_MI_MI_DMA_H
#define LIBS_NITROSDK_MI_MI_DMA_H

#include <nitro/types.h>
#include "base.h"

typedef void (*DmaCb_w48)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MIi_DmaFill32(u32 ch, u32 dest, u32 src, u32 size, BOOL flag);
void MIi_DmaCopy32(u32 ch, u32 src, u32 dest, u32 size, BOOL flag);
void MIi_DmaCopy16(u32 ch, u32 src, u32 dest, u32 size, BOOL flag);
void MIi_DmaFill32Async(u32 ch, u32 dest, u32 src, u32 size, DmaCb_w48 cb, void *arg, BOOL flag);
void MIi_DmaCopy32Async(u32 ch, u32 src, u32 dest, u32 size, DmaCb_w48 cb, void *arg, BOOL flag);
void MI_WaitDma(u32 ch);
void MI_StopDma(u32 ch);
void MI_StopAllDma(void);
void MIi_CheckAnotherAutoDMA(u32 ch, u32 mode);
void MIi_CheckDma0SourceAddress(u32 ch, u32 addr, u32 size, u32 dir);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_DMA_H */
