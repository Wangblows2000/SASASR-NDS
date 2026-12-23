#ifndef LIBS_NITROSDK_OS_OS_INTERRUPT_H
#define LIBS_NITROSDK_OS_OS_INTERRUPT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_irqTable.h"

typedef struct UnkStruct_021296d0 UnkStruct_021296d0;

typedef void (*IrqFn_w48)(void);

struct UnkStruct_021296d0 { u32 w0, w1, w2; };

#ifdef __cplusplus
extern "C" {
#endif

extern DmaIrqCb_w48 OSi_IrqCallbackInfo[];
extern u32 data_021296a4[];
extern void *data_021296a8[];
extern UnkStruct_021296d0 data_021296d0[];
extern UnkStruct_021296d0 data_021296d4[];
extern UnkStruct_021296d0 data_021296d8[];

void OS_InitIrqTable(void);
void OS_SetIrqFunction(u32 mask, IrqFn_w48 fn);
IrqFn_w48 OS_GetIrqFunction(u32 mask);
void OSi_EnterDmaCallback(u32 idx, u32 func, u32 arg);
void OSi_EnterTimerCallback(u32 idx, u32 func, u32 arg);
s32 OS_SetIrqMask(s32 p0);
s32 OS_EnableIrqMask(s32 p0);
s32 OS_DisableIrqMask(s32 p0);
s32 OS_ResetRequestIrqMask(s32 p0);
void OS_SetIrqStackChecker(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_INTERRUPT_H */
