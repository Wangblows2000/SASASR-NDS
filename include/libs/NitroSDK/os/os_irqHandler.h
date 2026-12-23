#ifndef LIBS_NITROSDK_OS_OS_IRQHANDLER_H
#define LIBS_NITROSDK_OS_OS_IRQHANDLER_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 OSi_IrqThreadQueue[];

void OS_IrqHandler(void);
void OS_IrqHandler_ThreadSwitch(void);
void OS_WaitIrq(BOOL clear, u32 mask);
void OS_WaitAnyIrq(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_IRQHANDLER_H */
