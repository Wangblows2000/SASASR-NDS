#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c0848_st {
    u8 pad[8];
    void *f8;
    struct UnkStruct_020c0848_st *next;
} UnkStruct_020c0848_st;

typedef struct {
    void *cur;
    void *tail;
    UnkStruct_020c0848_st *list;
} UnkStruct_020c0848_ext;

typedef struct {
    u8 pad[0x1c];
    void *end;
} UnkStruct_020c0848;

static inline UnkStruct_020c0848_ext *HeapExt(UnkStruct_020c0848 *heap) {
    return (UnkStruct_020c0848_ext *)((u32)heap + 0x24);
}

void func_020c0848(UnkStruct_020c0848 *heap) {
    UnkStruct_020c0848_ext *ext = HeapExt(heap);
    UnkStruct_020c0848_st *s;
    for (s = ext->list; s != 0; s = s->next) {
        s->f8 = heap->end;
    }
    ext->tail = heap->end;
}

#pragma thumb reset
