#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x10];
    u16 groupId;
} UnkStruct_020c0784_ext;

static inline UnkStruct_020c0784_ext *HeapExt(void *heap) {
    return (UnkStruct_020c0784_ext *)((u32)heap + 0x24);
}

u16 NNS_FndSetGroupIDForExpHeap(void *heap, u16 id) {
    UnkStruct_020c0784_ext *ext = HeapExt(heap);
    u16 old = ext->groupId;
    ext->groupId = id;
    return old;
}

#pragma thumb reset
