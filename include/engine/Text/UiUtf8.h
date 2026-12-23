#ifndef ENGINE_TEXT_UIUTF8_H
#define ENGINE_TEXT_UIUTF8_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void Text_Utf8ToUtf16(volatile u16 *d, const s8 *s);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXT_UIUTF8_H */
