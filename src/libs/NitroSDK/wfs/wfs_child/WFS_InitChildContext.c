#include <nitro/types.h>

typedef struct UnkNode_020dda5c {
    struct UnkNode_020dda5c *next;
    u8 pad04[0xa4 - 4];
} UnkNode_020dda5c;

typedef struct UnkEnt_020dda5c {
    u8 pad[0x28];
} UnkEnt_020dda5c;

typedef struct UnkStruct_020dda5c {
    u32 f000;                           /* 0x000 */
    u32 f004;                           /* 0x004 */
    u32 f008;                           /* 0x008 */
    u32 flags;                          /* 0x00c */
    u8 q[4];                            /* 0x010 */
    UnkNode_020dda5c *freeList;         /* 0x014 */
    u8 pad018[0x5a0 - 0x18];
    UnkNode_020dda5c nodes[2];          /* 0x5a0 */
    u8 pad6e8[0x6e8 - 0x6e8];
    u32 a[16];                          /* 0x6e8 */
    u32 b[16];                          /* 0x728 */
    UnkEnt_020dda5c *ptr[16];           /* 0x768 */
    UnkEnt_020dda5c ent[16];            /* 0x7a8 */
    u32 fa28;                           /* 0xa28 */
    u32 fa2c;                           /* 0xa2c */
    u8 pada30[0xa34 - 0xa30];
    u32 fa34;                           /* 0xa34 */
    u32 fa38;                           /* 0xa38 */
    u8 pada3c[0xa5c - 0xa3c];
    u32 fa5c;                           /* 0xa5c */
    u8 pada60[0xa68 - 0xa60];
    u32 fa68;                           /* 0xa68 */
    u8 pada6c[0xa74 - 0xa6c];
    u32 fa74;                           /* 0xa74 */
} UnkStruct_020dda5c;

void WBT_InitContext(void *q, void *owner, void *cb);
void WFSi_ChildEventCallback(void);

#pragma thumb on

void WFS_InitChildContext(UnkStruct_020dda5c *p, u32 a, u32 b, u32 c) {
    UnkNode_020dda5c *n;
    int i;
    p->f000 = a;
    p->flags &= ~1;
    p->f004 = b;
    p->f008 = c;
    for (i = 0; i < 16; i++) {
        p->ptr[i] = &p->ent[i];
        p->a[i] = 0;
        p->b[i] = 0;
    }
    p->fa28 = 0;
    p->fa2c = 0;
    p->fa5c = 0;
    p->fa68 = 0;
    p->fa38 = 0;
    p->fa34 = 0;
    p->fa74 = 0;
    WBT_InitContext(p->q, p, WFSi_ChildEventCallback);
    i = 2;
    n = p->nodes;
    while (--i >= 0) {
        n->next = p->freeList;
        p->freeList = n;
        n++;
    }
}

#pragma thumb reset
