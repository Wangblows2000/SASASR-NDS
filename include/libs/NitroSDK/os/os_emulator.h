#ifndef LIBS_NITROSDK_OS_OS_EMULATOR_H
#define LIBS_NITROSDK_OS_OS_EMULATOR_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kDeviceTypes_os_emulator[];
extern u8 data_02113c94[];

void OS_GetConsoleType(void);
s32 OSi_DetectDeviceType(void);
s32 OS_IsRunOnEmulator(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_EMULATOR_H */
