#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 link[8];
    u32 size;
    void (*cb)(void *p, u32 size, u32 a, u32 b);
    u32 arg0;
    u32 arg1;
    u8 pad18[8];
    u8 body[4];
} UnkBlock_020c794c;

typedef struct {
    void *heap;
    u8 list[0xc];
} UnkHeap_020c794c;

void *NNS_FndAllocFromFrmHeapEx(void *heap, u32 size, u32 align);
void *NNS_FndGetPrevListObject(void *list, void *obj);
void NNS_FndAppendListObject(void *list, void *obj);

void *NNS_SndHeapAlloc(UnkHeap_020c794c *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1) {
    UnkBlock_020c794c *b = (UnkBlock_020c794c *)NNS_FndAllocFromFrmHeapEx(h->heap, ((size + 0x1f) & ~0x1f) + 0x20, 0x20);
    void *grp;
    if (b == NULL) {
        return NULL;
    }
    grp = NNS_FndGetPrevListObject(h->list, NULL);
    b->size = size;
    b->cb = cb;
    b->arg0 = arg0;
    b->arg1 = arg1;
    NNS_FndAppendListObject(grp, b);
    return b->body;
}

#pragma thumb reset
