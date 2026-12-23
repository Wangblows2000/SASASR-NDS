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

extern UnkHeapList_020c66d8 sPlayer[];

UnkHeap_020c66d8 *NNS_SndHeapAlloc(void *heap, u32 size, void (*cb)(void *), u32 a, u32 b);
void *NNS_SndHeapCreate(void *p, u32 size);
void NNS_FndAppendListObject(void *list, void *obj);
void PlayerHeapDisposeCallback(void *p);

BOOL NNS_SndPlayerCreateHeap(u32 idx, void *heap, u32 size) {
    UnkHeap_020c66d8 *p = NNS_SndHeapAlloc(heap, size + 0x14, PlayerHeapDisposeCallback, 0, 0);
    void *d;
    if (p == NULL) {
        return FALSE;
    }
    p->f0c = NULL;
    p->idx = idx;
    p->data = NULL;
    d = NNS_SndHeapCreate(p->body, size);
    if (d == NULL) {
        return FALSE;
    }
    p->data = d;
    NNS_FndAppendListObject(sPlayer[idx].list, p);
    return TRUE;
}

#pragma thumb reset
