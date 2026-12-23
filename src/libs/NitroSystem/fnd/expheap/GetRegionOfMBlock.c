#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 attr;
    u32 size;
    u32 f8;
    u32 fc;
} UnkStruct_020c03d0_hdr;

typedef struct {
    void *start;
    void *end;
} UnkStruct_020c03d0;

static inline void *PtrAdd(void *p, u32 n) {
    return (void *)((u32)p + n);
}

static inline void *PtrSub(void *p, u32 n) {
    return (void *)((u32)p - n);
}

static inline u16 BlockAlign(const UnkStruct_020c03d0_hdr *h) {
    return (u16)((h->attr >> 8) & 0x7f);
}

static inline void *BlockData(UnkStruct_020c03d0_hdr *h) {
    return PtrAdd(h, sizeof(UnkStruct_020c03d0_hdr));
}

static inline void *BlockEnd(UnkStruct_020c03d0_hdr *h) {
    return (void *)(h->size + (u32)BlockData(h));
}

void GetRegionOfMBlock(UnkStruct_020c03d0 *out, UnkStruct_020c03d0_hdr *h) {
    out->start = PtrSub(h, BlockAlign(h));
    out->end = BlockEnd(h);
}

#pragma thumb reset
