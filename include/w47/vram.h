#ifndef W47_VRAM_H
#define W47_VRAM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 x0;
    u32 x4;
    u32 base;
    u32 offset;
    u32 addr;
    u32 bank;
} W47_VramSlot;

extern u32 data_02113a80;

void func_020d4c0c(u32 dma, const void *src, void *dst, u32 size, void *cb, void *arg, BOOL flag);
void func_020d4a9c(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
void func_020d5088(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif
#endif
