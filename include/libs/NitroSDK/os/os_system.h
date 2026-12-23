#ifndef LIBS_NITROSDK_OS_OS_SYSTEM_H
#define LIBS_NITROSDK_OS_OS_SYSTEM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

u32 OS_EnableInterrupts(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
u32 OS_DisableInterrupts_IrqAndFiq(void);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 state);
u32 OS_GetCpsrIrq(void);
u32 OS_GetProcMode(void);
void OS_SpinWait(u32 n);
void OS_SpinWaitSysCycles(s32 p0);
void OS_WaitVBlankIntr(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_SYSTEM_H */
