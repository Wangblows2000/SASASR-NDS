#ifndef LIBS_NITROSDK_OS_OS_CONTEXT_H
#define LIBS_NITROSDK_OS_OS_CONTEXT_H

#include <nitro/types.h>
#include "base.h"

#define OS_CONSOLE_NITRO     0x80000000
#define OS_CONSOLE_ENSATA    0x10000000    /* emulator bit; never set by this build */
#define OS_CONSOLE_SIZE_MASK 0x0000000f    /* mask used by the arena code */
#define OS_CONSOLE_SIZE_4MB  0x00000001

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitContext(void *ctx, u32 pc, u32 sp);
BOOL OS_SaveContext(void *ctx);
void OS_LoadContext(void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_CONTEXT_H */
