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

void *func_020c0300(void *list, void *obj);
void func_020c02b4(void *list, void *obj);
void func_020c08b0(void *heap, u32 flags);
void func_020c79e8(void);
void func_020c79c0(UnkHeap_020c78dc *h);

void func_020c78dc(UnkHeap_020c78dc *h) {
    void *grp;
    UnkBlock_020c78dc *b;
    BOOL called = FALSE;
    for (grp = func_020c0300(h->list, NULL); grp != NULL; grp = func_020c0300(h->list, NULL)) {
        b = NULL;
        while ((b = (UnkBlock_020c78dc *)func_020c0300(grp, b)) != NULL) {
            if (b->cb != NULL) {
                b->cb(b->body, b->arg0, b->arg1, b->arg2);
                called = TRUE;
            }
        }
        func_020c02b4(h->list, grp);
    }
    func_020c08b0(h->heap, 3);
    if (called) {
        func_020c79e8();
    }
    func_020c79c0(h);
}

#pragma thumb reset
