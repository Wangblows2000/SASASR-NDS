#ifndef LIBS_NITROSDK_STD_STD_SSCANF_H
#define LIBS_NITROSDK_STD_STD_SSCANF_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 STD_TSScanf(char *buf, const char *fmt, ...);
BOOL STDi_IsSpace(s32 c);
void STDi_FillBitset(u32 *bm, u32 start, u32 end);
s32 STD_TVSScanf(const char *buf, const char *fmt, __builtin_va_list ap);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_STD_STD_SSCANF_H */
