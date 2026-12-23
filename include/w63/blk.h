#ifndef W63_BLK_H
#define W63_BLK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* block allocator pair at sAllocators_util_obj (2 x 0x228) */
typedef struct UnkNode_02120390 {
    struct UnkNode_02120390 *prev;  /* 0x0 */
    struct UnkNode_02120390 *next;  /* 0x4 */
    u32 addr;                       /* 0x8 */
    u8 n;                           /* 0xc */
    u8 padd[3];
} UnkNode_02120390;

typedef struct UnkEntry_02120390 {
    u8 heap[0x200];             /* 0x000 */
    UnkNode_02120390 head;      /* 0x200 */
    UnkNode_02120390 tail;      /* 0x210 */
    void *f220;                 /* 0x220 */
    void *f224;                 /* 0x224 */
} UnkEntry_02120390;

extern UnkEntry_02120390 *sAllocators_util_obj;

#ifdef __cplusplus
}
#endif
#endif
