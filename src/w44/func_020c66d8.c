#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *data;
    void *f0c;
    u32 idx;
    u8 body[4];
} UnkHeap_020c66d8;

typedef struct {
    u8 pad0[0xc];
    u8 list[0x18];
} UnkHeapList_020c66d8;

extern UnkHeapList_020c66d8 data_02126808[];

UnkHeap_020c66d8 *func_020c794c(void *heap, u32 size, void (*cb)(void *), u32 a, u32 b);
void *func_020c7880(void *p, u32 size);
void func_020c0224(void *list, void *obj);
void func_020c6c48(void *p);

BOOL func_020c66d8(u32 idx, void *heap, u32 size) {
    UnkHeap_020c66d8 *p = func_020c794c(heap, size + 0x14, func_020c6c48, 0, 0);
    void *d;
    if (p == NULL) {
        return FALSE;
    }
    p->f0c = NULL;
    p->idx = idx;
    p->data = NULL;
    d = func_020c7880(p->body, size);
    if (d == NULL) {
        return FALSE;
    }
    p->data = d;
    func_020c0224(data_02126808[idx].list, p);
    return TRUE;
}

#pragma thumb reset
