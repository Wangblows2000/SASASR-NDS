#ifndef W9_KTAB_H
#define W9_KTAB_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9KEnt {
    u32 key;
    u32 unk4;
    s32 value;
} W9KEnt;

typedef struct W9KTab {
    u32 count;
    u8 unk4[0x24];
    W9KEnt ents[1];     /* 0x28 */
} W9KTab;

static inline W9KEnt *W9KTab_Find(W9KTab *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ents[i].key) return &t->ents[i];
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
#endif
