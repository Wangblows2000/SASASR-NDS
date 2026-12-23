#ifndef LIBS_NITROSDK_OS_OS_PXI_H
#define LIBS_NITROSDK_OS_OS_PXI_H

#include <nitro/types.h>
#include "base.h"

#define OS_PXI_COMMAND_MASK    0x7f00
#define OS_PXI_COMMAND_SHIFT   8
#define OS_PXI_COMMAND_RESET   0x10

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sIsResetOccurred_os_pxi[];

s32 OSi_IsResetOccurred(void);
void OSi_CommonCallback(s32 p0, s32 p1);
void OSi_SendToPxi(u32 x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_PXI_H */
