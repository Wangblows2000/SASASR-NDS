#ifndef LIBS_NITROSDK_MB_MB_CACHE_H
#define LIBS_NITROSDK_MB_MB_CACHE_H

#include <nitro/types.h>
#include "base.h"

#define MB_CACHE_PIECE_SIZE 0x4400        /* three pieces when the ROM code does not fit in the segment buffer */

#ifdef __cplusplus
extern "C" {
#endif

void MBi_InitCache(s32 p0);
void MBi_AttachCacheBuffer(u8 *obj, u32 a, u32 b, u32 c, u32 d);
BOOL MBi_ReadFromCache(u32 *obj, u32 addr, void *dst, u32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_CACHE_H */
