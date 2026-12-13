#ifndef W71_FS_H
#define W71_FS_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

struct W71Arc;

/* file/command object queued on an archive (size 0x48) */
typedef struct W71File {
    struct W71File *next; /* 0x00 */
    u32 f4;
    struct W71Arc *arc;   /* 0x08 */
    u32 flags;            /* 0x0c */
    u32 f10;
    u32 result;           /* 0x14 */
    u8 queue[8];          /* 0x18 */
    u8 pad20[0x48 - 0x20];
} W71File;

typedef struct W71Arc {
    u32 f0;
    u32 f4;
    W71File *list;   /* 0x08 */
    u8 queue[8];     /* 0x0c */
    u32 flags;       /* 0x14 */
} W71Arc;

#ifdef __cplusplus
}
#endif

#endif
