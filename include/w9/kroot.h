#ifndef W9_KROOT_H
#define W9_KROOT_H
#include <nitro/types.h>
#include "w9/kset.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9KRootHdr {
    u32 unk0;
    u32 count;      /* 0x04 */
    u32 tab[1];     /* 0x08 */
} W9KRootHdr;

typedef struct W9KNamed {
    u32 key;
} W9KNamed;

typedef struct W9KRoot {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
} W9KRoot;

extern u32 func_020e378c(const char *s);
extern u32 func_02060de8(const char *s, u32 len, u32 poly);

static inline u32 W9_HashName(const char *s) {
    return func_02060de8(s, func_020e378c(s), 0x04c11db7);
}

#ifdef __cplusplus
}
#endif
#endif
