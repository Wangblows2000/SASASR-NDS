#ifndef W9_RLIST_H
#define W9_RLIST_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9RItem {
    u8 unk0[0xc];
    s16 idx;        /* 0x0c */
    u8 unkE;
    u8 list;        /* 0x0f */
} W9RItem;

typedef struct W9RList {
    u8 unk0;
    u8 pad1[3];
    W9RItem *lists[4][0x200];   /* 0x0004 */
    s32 counts[4];              /* 0x2004 */
    u8 dirty[4];                /* 0x2014 */
    u8 arr[0x20];               /* 0x2018 */
    u8 pad2038[0x64];
    u8 unk209c;                 /* 0x209c */
} W9RList;

#ifdef __cplusplus
}
#endif
#endif
