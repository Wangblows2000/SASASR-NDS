#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *cur;
    u32 f4;
    void *f8;
} UnkStruct_020c0838_ext;

typedef struct {
    u8 pad[0x18];
    void *start;
} UnkStruct_020c0838;

static inline UnkStruct_020c0838_ext *HeapExt(UnkStruct_020c0838 *heap) {
    return (UnkStruct_020c0838_ext *)((u32)heap + 0x24);
}

void func_020c0838(UnkStruct_020c0838 *heap) {
    UnkStruct_020c0838_ext *ext = HeapExt(heap);
    ext->cur = heap->start;
    ext->f8 = 0;
}

#pragma thumb reset
