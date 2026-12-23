#ifndef LIBS_NITROSDK_OS_OS_IRQTABLE_H
#define LIBS_NITROSDK_OS_OS_IRQTABLE_H

#include <nitro/types.h>
#include "base.h"

#define OS_IRQ_TABLE_MAX 22                /* entries of OS_IRQTable (027e0000) */

typedef void (*DmaIrqCb_w48)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

extern u16 OSi_IrqCallbackInfoIndex[];

void OS_IrqDummy(void);
void OSi_IrqCallback(u32 ch);
void OSi_IrqDma0(void);
void OSi_IrqDma1(void);
void OSi_IrqDma2(void);
void OSi_IrqDma3(void);
void OSi_IrqTimer0(void);
void OSi_IrqTimer1(void);
void OSi_IrqTimer2(void);
void OSi_IrqTimer3(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_IRQTABLE_H */
