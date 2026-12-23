#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u8 *(*alloc)(u32, u32, u32);
    u32 unk1c;
} UnkStruct_020485e8;

u8 *WFSi_AllocAligned(UnkStruct_020485e8 *a, u32 size, u32 align) {
    u8 *p;
    u8 *res;
    align = (align + 3) & ~3;
    p = a->alloc(a->unk1c, align + ((size + (align - 1)) & ~(align - 1)), 0);
    if (p != NULL) {
        res = (u8 *)((align + (u32)p) & ~(align - 1));
        *(u32 *)(res - 4) = res - p;
    }
    return res;
}

#pragma thumb reset
