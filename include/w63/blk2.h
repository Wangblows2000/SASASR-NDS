#ifndef W63_BLK2_H
#define W63_BLK2_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* block allocator pair at sAllocators_util_obj_vram (2 x 0x1a0) */
typedef struct UnkNode_021203cc {
    struct UnkNode_021203cc *prev;  /* 0x0 */
    struct UnkNode_021203cc *next;  /* 0x4 */
    u16 pos;                        /* 0x8 */
    u16 len;                        /* 0xa */
} UnkNode_021203cc;

typedef struct UnkEntry_021203cc {
    u8 heap[0x180];             /* 0x000 */
    UnkNode_021203cc head;      /* 0x180 */
    UnkNode_021203cc tail;      /* 0x18c */
    void *f198;                 /* 0x198 */
    void *f19c;                 /* 0x19c */
} UnkEntry_021203cc;

extern UnkEntry_021203cc *sAllocators_util_obj_vram;

#ifdef __cplusplus
}
#endif
#endif
