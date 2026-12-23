#ifndef LIBS_NITROSDK_STD_STD_SPRINTF_H
#define LIBS_NITROSDK_STD_STD_SPRINTF_H

#include <nitro/types.h>
#include "base.h"

typedef struct SBuf_w189 SBuf_w189;

struct SBuf_w189 {
    u32 rem;
    char *p;
};

#ifdef __cplusplus
extern "C" {
#endif

void string_put_char(u8 *p0, s32 p1);
void string_fill_char(SBuf_w189 *b, char c, s32 n);
void string_put_string(SBuf_w189 *b, const char *s, s32 n);
s32 STD_TVSNPrintf(char *dst, u32 len, const char *fmt, __builtin_va_list ap);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_STD_STD_SPRINTF_H */
