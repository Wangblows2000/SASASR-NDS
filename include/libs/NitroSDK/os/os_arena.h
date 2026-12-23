#ifndef LIBS_NITROSDK_OS_OS_ARENA_H
#define LIBS_NITROSDK_OS_OS_ARENA_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 OSi_Initialized[];

void OS_InitArena(void);
void OS_InitArenaEx(void);
s32 OS_GetArenaHi(s32 p0);
s32 OS_GetArenaLo(s32 p0);
void *OS_GetInitArenaHi(u32 id);
void *OS_GetInitArenaLo(u32 id);
void OS_SetArenaHi(s32 p0, s32 p1);
void OS_SetArenaLo(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_ARENA_H */
