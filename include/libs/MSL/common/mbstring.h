#ifndef LIBS_MSL_COMMON_MBSTRING_H
#define LIBS_MSL_COMMON_MBSTRING_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 _current_locale[];

s32 mbtowc(void *a, const void *b, u32 n);
s32 __mbtowc_noconv(u8 *p0, u8 *p1, s32 p2);
s32 __wctomb_noconv(u8 *p0, s32 p1);
void wctomb(s32 p0, s32 p1);
u32 wcstombs(char *s, const u16 *pwcs, u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_MBSTRING_H */
