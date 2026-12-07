#ifndef W9_SUB20_H
#define W9_SUB20_H
#include <nitro/types.h>
#include <w1/handle.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W9Sub20Ent {
    u32 key;    /* 0x00 */
    s32 off;    /* 0x04 */
    s32 off2;   /* 0x08 */
    u32 unkC;
} W9Sub20Ent;

typedef struct W9Sub20 {
    u8 unk0[0x8];
    s32 count2;             /* 0x008 */
    u8 unkC[0x20];
    W9Sub20Ent ents[0x40];  /* 0x02c */
    u32 count;              /* 0x42c */
    u8 unk430[0x8];
    u32 keys2[0x20];        /* 0x438 */
    u32 dataSize;           /* 0x4b8 */
    u8 data[1];             /* 0x4bc */
} W9Sub20;

typedef struct W9Obj20 {
    u8 unk0[0x20];
    W9Sub20 *sub;           /* 0x20 */
} W9Obj20;

typedef struct W9Blob40 {
    u32 w[16];
} W9Blob40;

#ifdef __cplusplus
}
#endif
#endif
