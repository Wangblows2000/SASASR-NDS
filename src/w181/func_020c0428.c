#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 attr;
    u32 size;
    void *prev;
    void *next;
} UnkStruct_020c0428_hdr;

typedef struct {
    void *start;
    void *end;
} UnkStruct_020c0428;

static inline void *PtrAdd(void *p, u32 n) {
    return (void *)((u32)p + n);
}

static inline u32 PtrDiff(const void *a, const void *b) {
    return (u32)b - (u32)a;
}

UnkStruct_020c0428_hdr *func_020c0428(const UnkStruct_020c0428 *r, u16 v) {
    UnkStruct_020c0428_hdr *h = (UnkStruct_020c0428_hdr *)r->start;
    h->f0 = v;
    h->attr = 0;
    h->size = PtrDiff(PtrAdd(h, sizeof(UnkStruct_020c0428_hdr)), r->end);
    h->prev = 0;
    h->next = 0;
    return h;
}

#pragma thumb reset
