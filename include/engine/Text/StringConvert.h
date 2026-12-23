#ifndef ENGINE_TEXT_STRINGCONVERT_H
#define ENGINE_TEXT_STRINGCONVERT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char sNarrowString[];

char *String_WideToNarrow(const u16 *s);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXT_STRINGCONVERT_H */
