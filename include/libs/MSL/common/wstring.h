#ifndef LIBS_MSL_COMMON_WSTRING_H
#define LIBS_MSL_COMMON_WSTRING_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

u32 wcslen(const u16 *s);
u16 *wcscpy(u16 *dst, const u16 *src);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_WSTRING_H */
