#ifndef ENGINE_CORE_NAMEHASH_H
#define ENGINE_CORE_NAMEHASH_H

#include <nitro/types.h>
#include "base.h"

typedef struct NameHash NameHash;

struct NameHash {
    /* 000 */ u32 hash;
};

#ifdef __cplusplus
extern "C" {
#endif

u32 NameHash_FromString(void *self, const s8 *s);
void NameHash_FromStringNoCase(u32 *out, const s8 *s);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_CORE_NAMEHASH_H */
