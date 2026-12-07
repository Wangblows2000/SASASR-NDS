#ifndef W9_KSET_H
#define W9_KSET_H
#include <nitro/types.h>
#include "w9/ktab.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9KObj {
    u32 unk0;
    u32 key;    /* 0x04 */
} W9KObj;

typedef struct W9KSet {
    u8 unk0[0x24];
    u32 count;          /* 0x24 */
    W9KTab *objs[1];    /* 0x28 */
} W9KSet;

#ifdef __cplusplus
}
#endif
#endif
