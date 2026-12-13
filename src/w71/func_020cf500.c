#include <nitro/types.h>

#pragma thumb on

typedef struct UnkVram_02129504 {
    u32 f0;
    u8 *base;   /* 0x04 */
    u8 pad8[0x10];
    u8 *ext;    /* 0x18 */
    u32 split;  /* 0x1c */
} UnkVram_02129504;

extern UnkVram_02129504 data_02129504;
extern u32 data_02113a80;

void func_020d4a9c(u32 dma, const void *src, void *dst, u32 size, u32 f);
void func_020d5088(const void *src, void *dst, u32 size);
void func_020d4c0c(u32 dma, const void *src, void *dst, u32 size, u32 a, u32 b, u32 c);

static inline void CopyFast(const void *src, void *dst, u32 size) {
    u32 dma = data_02113a80;
    if (dma != (u32)-1 && size > 0x30) {
        func_020d4a9c(dma, src, dst, size, 1);
    } else {
        func_020d5088(src, dst, size);
    }
}

static inline void Copy(const void *src, void *dst, u32 size) {
    u32 dma = data_02113a80;
    if (dma != (u32)-1) {
        func_020d4c0c(dma, src, dst, size, 0, 0, 1);
    } else {
        func_020d5088(src, dst, size);
    }
}

void func_020cf500(const void *src, u32 ofs, u32 size) {
    u8 *ext = data_02129504.ext;
    u8 *dst;

    if (ext == NULL) {
        dst = data_02129504.base + ofs;
    } else if (ofs + size < data_02129504.split) {
        dst = data_02129504.base + ofs;
    } else if (ofs >= data_02129504.split) {
        dst = ext + ofs - data_02129504.split;
    } else {
        u32 n = data_02129504.split - ofs;
        CopyFast(src, data_02129504.base + ofs, n);
        Copy((const u8 *)src + n, ext, size - n);
        return;
    }
    Copy(src, dst, size);
}

#pragma thumb reset
