#ifndef W48_GXDMA_H
#define W48_GXDMA_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*GxDmaCb_w48)(void *arg);

typedef struct {
    volatile BOOL busy;
    u32 ch;
    u32 src;
    u32 size;
    GxDmaCb_w48 cb;
    void *arg;
    u32 fifoIrq;
    void *handler;
} GxDmaWork_w48;
extern GxDmaWork_w48 sDmaParams_mi_dma_gxcommand;

#ifdef __cplusplus
}
#endif
#endif
