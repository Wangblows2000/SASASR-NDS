#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 count;
    u16 flags;
    u32 data;
} UnkStruct_020c11c0;

static inline void *PtrAdd(u32 p, u32 n) {
    return (void *)(p + n);
}

void *GetPtrOamArrayHead_(const UnkStruct_020c11c0 *p) {
    if (p->flags & 1) {
        return PtrAdd(p->data, p->count * 16);
    } else {
        return PtrAdd(p->data, p->count * 8);
    }
}

#pragma thumb reset
