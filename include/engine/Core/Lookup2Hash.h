#ifndef ENGINE_CORE_LOOKUP2HASH_H
#define ENGINE_CORE_LOOKUP2HASH_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void Hash_Lookup2Mix(u32 *a, u32 *b, u32 *c);
u32 Hash_Lookup2(const u8 *k, u32 length, u32 initval);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_CORE_LOOKUP2HASH_H */
