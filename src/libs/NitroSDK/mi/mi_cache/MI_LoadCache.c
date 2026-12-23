#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);

typedef struct UnkNode_020d61b4 {
    struct UnkNode_020d61b4 *next;
    u32 index;
    u8 *data;
} UnkNode_020d61b4;

typedef struct {
    u32 shift;
    UnkNode_020d61b4 *list4;
    UnkNode_020d61b4 *list8;
    UnkNode_020d61b4 *listc;
    u32 n10;
    u32 n14;
    u32 n18;
} UnkStruct_020d61b4;

typedef struct {
    void *ctx;
    void (*fn)(void *ctx, u8 *data, u32 offset, u32 size);
} UnkCb_020d61b4;

void MI_LoadCache(UnkStruct_020d61b4 *p, UnkCb_020d61b4 *cb) {
    UnkNode_020d61b4 *node;
    for (;;) {
        s32 e;
        node = p->listc;
        if (node == NULL) {
            break;
        }
        cb->fn(cb->ctx, node->data, node->index << p->shift, 1 << p->shift);
        e = OS_DisableInterrupts();
        p->listc = node->next;
        node->next = p->list4;
        p->list4 = node;
        p->n10++;
        p->n18++;
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset
