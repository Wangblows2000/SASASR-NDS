#include <nitro/types.h>

typedef struct {
    u32 fmt;
    u32 unk4;
    u32 size;
    void *data;
} UnkPal_020c32f0;

typedef struct {
    u16 num;
    u16 unk2;
    u16 *idx;
} UnkCmp_020c32f0;

extern u32 GXi_DmaId;
void DC_FlushRange(const void *addr, u32 size);
void MIi_DmaCopy16(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);

static inline u32 GetDmaNo_020c32f0(void)
{
    u32 n = GXi_DmaId;
    if (n > 3) {
        n = (u32)-1;
    }
    return n;
}

static inline void Copy_020c32f0(const void *src, void *dst, u32 size)
{
    u32 dma = GetDmaNo_020c32f0();
    if (dma != (u32)-1) {
        MIi_DmaCopy16(dma, src, dst, size, TRUE);
    } else {
        MIi_CpuCopy16(src, dst, size);
    }
}

#pragma thumb on
void LoadBGPlttToNormalPltt(s32 slot, const UnkPal_020c32f0 *pal, const UnkCmp_020c32f0 *cmp)
{
    u8 *dst;
    s32 i;
    u32 sz;
    s32 n;

    DC_FlushRange(pal->data, pal->size);
    if (slot <= 3) {
        dst = (u8 *)0x05000000;
    } else {
        dst = (u8 *)0x05000400;
    }
    if (cmp != NULL) {
        switch (pal->fmt) {
        case 3:
            sz = 0x20;
            break;
        case 4:
            sz = 0x200;
            break;
        default:
            sz = 0;
            break;
        }
        n = cmp->num;
        for (i = 0; i < n; i++) {
            Copy_020c32f0((u8 *)pal->data + sz * i, dst + cmp->idx[i] * sz, sz);
        }
    } else {
        u32 dma = GetDmaNo_020c32f0();
        u32 size = pal->size;
        const void *src = pal->data;
        if (dma != (u32)-1) {
            MIi_DmaCopy16(dma, src, dst, size, TRUE);
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
    }
}
#pragma thumb reset
