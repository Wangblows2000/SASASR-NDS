#ifndef LIBS_NITROSDK_STD_STD_STRING_H
#define LIBS_NITROSDK_STD_STD_STRING_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

char *STD_CopyString(char *dst, const char *src);
s32 STD_CopyLString(char *dst, const char *src, s32 n);
s32 STD_GetStringLength(const char *s);
s32 STD_ConcatenateString(s32 p0, s32 p1);
s32 STD_CompareString(const u8 *a, const u8 *b);
s32 STD_CompareNString(const u8 *a, const u8 *b, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_STD_STD_STRING_H */
