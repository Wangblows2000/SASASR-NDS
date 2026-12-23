#include <nitro/types.h>

typedef struct UnkNode_020dd458 {
    struct UnkNode_020dd458 *next;
    u8 pad04[0xa4 - 4];
} UnkNode_020dd458;

typedef struct UnkStruct_020dd458 {
    u32 f000;                       /* 0x000 */
    u32 f004;                       /* 0x004 */
    u32 f008;                       /* 0x008 */
    u32 f00c;                       /* 0x00c */
    u32 f010;                       /* 0x010 */
    u8 pad014[0x414 - 0x14];
    u32 f414;                       /* 0x414 */
    u32 f418;                       /* 0x418 */
    u8 pad41c[0x470 - 0x41c];
    u32 f470;                       /* 0x470 */
    u32 f474;                       /* 0x474 */
    u32 f478;                       /* 0x478 */
    u32 f47c;                       /* 0x47c */
    u32 f480;                       /* 0x480 */
    u8 pad484[0x544 - 0x484];
    u32 f544;                       /* 0x544 */
    u32 f548;                       /* 0x548 */
    u32 f54c;                       /* 0x54c */
    u8 pad550[0x750 - 0x550];
    u8 q[4];                        /* 0x750 */
    UnkNode_020dd458 *freeList;     /* 0x754 */
    u8 pad758[0xa3c - 0x758];
    u32 fa3c;                       /* 0xa3c */
    s16 fa40;                       /* 0xa40 */
    s16 fa42;                       /* 0xa42 */
    u8 pada44[0xce0 - 0xa44];
    UnkNode_020dd458 nodes[2];      /* 0xce0 */
    u32 fe28;                       /* 0xe28 */
} UnkStruct_020dd458;

void MI_CpuFill8(void *dst, s32 v, u32 n);
void WBT_InitContext(void *q, void *owner, void *cb);
void WFSi_ParentEventCallback(void);

#pragma thumb on

void WFS_InitParentContext(UnkStruct_020dd458 *p, u32 a, u32 b, u32 c, u32 d) {
    int i;
    UnkNode_020dd458 *n;
    MI_CpuFill8(p, 0, sizeof(UnkStruct_020dd458));
    p->f000 = a;
    p->f004 = b;
    p->f470 = c;
    p->f548 = d;
    p->f414 = 0;
    p->f418 = 0;
    p->f47c = 0;
    p->f480 = 0;
    p->fe28 = 0;
    p->f474 = 1;
    p->f478 = 0;
    p->f544 = 0;
    p->f54c = 0;
    p->f010 = 0;
    p->f008 = 0;
    p->f00c = 0;
    WBT_InitContext(p->q, p, WFSi_ParentEventCallback);
    i = 2;
    n = p->nodes;
    while (--i >= 0) {
        n->next = p->freeList;
        p->freeList = n;
        n++;
    }
    p->fa3c = 0;
    p->fa42 = d - 14;
    p->fa40 = 0;
}

#pragma thumb reset
