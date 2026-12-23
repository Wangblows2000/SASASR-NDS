#include <nitro/types.h>

#pragma thumb on

u32 MATH_CountLeadingZerosFunc(u32 x);

typedef struct UnkNode_020d5f74 {
    struct UnkNode_020d5f74 *next;
    u32 f4;
    u8 *data;
} UnkNode_020d5f74;

typedef struct {
    u32 shift;
    u32 f4;
    UnkNode_020d5f74 *free;
    u32 fc;
    u32 f10;
    u32 count;
    u32 f18;
} UnkStruct_020d5f74;

void MI_InitCache(UnkStruct_020d5f74 *p, u32 size, u8 *buf, u32 bufSize) {
    u32 n;
    UnkNode_020d5f74 *node;
    p->shift = 32 - MATH_CountLeadingZerosFunc(~size & (size - 1));
    p->f10 = 0;
    p->count = 0;
    p->f18 = 0;
    p->f4 = 0;
    p->free = NULL;
    p->fc = 0;
    n = bufSize / (size + sizeof(UnkNode_020d5f74));
    node = (UnkNode_020d5f74 *)(buf + n * size);
    p->count += n;
    for (; n != 0; n--) {
        node->f4 = 0;
        node->data = buf;
        node->next = p->free;
        p->free = node;
        buf += size;
        node++;
    }
}

#pragma thumb reset
