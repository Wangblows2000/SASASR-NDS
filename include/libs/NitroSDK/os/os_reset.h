#ifndef LIBS_NITROSDK_OS_OS_RESET_H
#define LIBS_NITROSDK_OS_OS_RESET_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u16 OSi_IsInitReset;

void OSi_DoResetSystem(void);
void OSi_DoBoot(void);
void OSi_CpuClear32(void);
void OSi_ReloadRomData(void);
void OSi_ReadCardRom32(void);
void OS_InitReset(void);
void OS_ResetSystem(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_RESET_H */
