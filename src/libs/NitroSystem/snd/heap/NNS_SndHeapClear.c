#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 link[8];
    u32 arg0;
    void (*cb)(void *p, u32 a, u32 b, u32 c);
    u32 arg1;
    u32 arg2;
    u8 pad18[8];
    u8 body[4];
} UnkBlock_020c78dc;

typedef struct {
    void *heap;
    u8 list[0xc];
} UnkHeap_020c78dc;

void *NNS_FndGetPrevListObject(void *list, void *obj);
void NNS_FndRemoveListObject(void *list, void *obj);
void NNS_FndFreeToFrmHeap(void *heap, u32 flags);
void EraseSync(void);
void NewSection(UnkHeap_020c78dc *h);

void NNS_SndHeapClear(UnkHeap_020c78dc *h) {
    void *grp;
    UnkBlock_020c78dc *b;
    BOOL called = FALSE;
    for (grp = NNS_FndGetPrevListObject(h->list, NULL); grp != NULL; grp = NNS_FndGetPrevListObject(h->list, NULL)) {
        b = NULL;
        while ((b = (UnkBlock_020c78dc *)NNS_FndGetPrevListObject(grp, b)) != NULL) {
            if (b->cb != NULL) {
                b->cb(b->body, b->arg0, b->arg1, b->arg2);
                called = TRUE;
            }
        }
        NNS_FndRemoveListObject(h->list, grp);
    }
    NNS_FndFreeToFrmHeap(h->heap, 3);
    if (called) {
        EraseSync();
    }
    NewSection(h);
}

#pragma thumb reset
