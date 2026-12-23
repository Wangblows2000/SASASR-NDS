#include <nitro/types.h>

#pragma thumb on

typedef struct UnkVram_02129504 {
    u32 f0;
    u8 *base;   /* 0x04 */
    u8 pad8[0x10];
    u8 *ext;    /* 0x18 */
    u32 split;  /* 0x1c */
} UnkVram_02129504;

extern UnkVram_02129504 sTexLoad_gx_load3d;
extern u32 GXi_DmaId;

void MIi_DmaCopy32(u32 dma, const void *src, void *dst, u32 size, u32 f);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MIi_DmaCopy32Async(u32 dma, const void *src, void *dst, u32 size, u32 a, u32 b, u32 c);

static inline void CopyFast(const void *src, void *dst, u32 size) {
    u32 dma = GXi_DmaId;
    if (dma != (u32)-1 && size > 0x30) {
        MIi_DmaCopy32(dma, src, dst, size, 1);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

static inline void Copy(const void *src, void *dst, u32 size) {
    u32 dma = GXi_DmaId;
    if (dma != (u32)-1) {
        MIi_DmaCopy32Async(dma, src, dst, size, 0, 0, 1);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

void GX_LoadTex(const void *src, u32 ofs, u32 size) {
    u8 *ext = sTexLoad_gx_load3d.ext;
    u8 *dst;

    if (ext == NULL) {
        dst = sTexLoad_gx_load3d.base + ofs;
    } else if (ofs + size < sTexLoad_gx_load3d.split) {
        dst = sTexLoad_gx_load3d.base + ofs;
    } else if (ofs >= sTexLoad_gx_load3d.split) {
        dst = ext + ofs - sTexLoad_gx_load3d.split;
    } else {
        u32 n = sTexLoad_gx_load3d.split - ofs;
        CopyFast(src, sTexLoad_gx_load3d.base + ofs, n);
        Copy((const u8 *)src + n, ext, size - n);
        return;
    }
    Copy(src, dst, size);
}

#pragma thumb reset
