#ifndef W9_DICT_H
#define W9_DICT_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9DictEnt {
    s8 name[0x10];      /* 0x00 */
    u32 size;           /* 0x10 */
    s32 value;          /* 0x14 */
    /* followed by size bytes */
} W9DictEnt;

typedef struct W9Dict {
    u32 unk0;
    u32 count1;         /* 0x04 */
    u32 count2;         /* 0x08 */
    u8 unkC[0x8];
    W9DictEnt first;    /* 0x14 */
} W9Dict;

BOOL TexturePack_NameEquals(const s8 *name, const s8 *str);

#ifdef __cplusplus
}
#endif
#endif
