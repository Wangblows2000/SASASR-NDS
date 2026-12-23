#ifndef LIBS_DWC_UTIL_UTIL_STRING_H
#define LIBS_DWC_UTIL_UTIL_STRING_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 DWCUtilString_GetLength(const u8 *s, s32 n);
s32 DWCUtilString_ToUtf16(u16 *dst, const u8 *src, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_STRING_H */
