#ifndef W25_WMCTX_H
#define W25_WMCTX_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} W25WmBuf;

typedef struct {
    u32 f0;
    u32 f4;
    W25WmBuf *f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    void *f1c;
    void *f20;
    void *f24;
} W25WmCtx;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, u8 v, u32 n);
void MIi_CpuCopy32(const void *src, void *dst, u32 n);

#ifdef __cplusplus
}
#endif

#endif

#ifndef W25_WMCTX2_H
#define W25_WMCTX2_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    void *(*f4)(u32 size);
    W25WmBuf *f8;
    void (*fc)(void *p);
    u8 pad10[0x10];
    u32 f20;
    u32 f24;
    void *f28;
    u32 f2c;
    u8 pad30[0xc];
    u32 f3c;
    u32 f40;
    u8 pad44[8];
    void *f4c;
    u8 pad50[4];
    void *f54;
    u32 f58;
    u32 f5c;
    u8 pad60[8];
    u32 f68;
    u32 f6c;
    u32 f70;
} W25WmCtx2;

#ifdef __cplusplus
}
#endif

#endif
