#ifndef LIBS_NITROSDK_OS_OS_VRAMEXCLUSIVE_H
#define LIBS_NITROSDK_OS_OS_VRAMEXCLUSIVE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u32 OSi_vramExclusive;
extern u16 OSi_vramLockId[];

u32 OsCountZeroBits(u32 x);
void OSi_InitVramExclusive(void);
void OSi_UnlockVram(u32 mask, u16 id);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_VRAMEXCLUSIVE_H */
