#include <nitro/types.h>

#pragma thumb on

void MI_CpuFill8(void *dst, u32 v, u32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 len);

typedef struct {
    u32 base;
    u8 *src;
    u8 *dst;
    u32 size;
} UnkStruct_020d2428;

void MBi_CopySecureAreaRange(UnkStruct_020d2428 *s, u32 start, u32 end, BOOL clear) {
    if (start < 0x4000) {
        start = 0x4000;
    }
    if (end > 0x8000) {
        end = 0x8000;
    }
    if (start < s->base) {
        start = s->base;
    }
    if (end > s->base + s->size) {
        end = s->base + s->size;
    }
    if (start < end) {
        if (clear) {
            MI_CpuFill8(s->dst + start, 0, end - start);
        } else {
            MI_CpuCopy8(s->src + start, s->dst + start, end - start);
        }
    }
}

#pragma thumb reset
