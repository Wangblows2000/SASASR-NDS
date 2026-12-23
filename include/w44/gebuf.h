#ifndef W44_GEBUF_H
#define W44_GEBUF_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* geometry command buffer state at NNS_G3dGeBuffer */
typedef struct {
    u32 count;
    u32 data[0xc0];
} W44GeBuf;

typedef struct {
    W44GeBuf *buf;
    volatile u32 dmaBusy;
    u32 useAsync;
} W44GeState;

extern W44GeState NNS_G3dGeBuffer;

void NNS_G3dGeFlushBuffer(void);
void NNS_G3dGeWaitSendDL(void);
void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n);

#ifdef __cplusplus
}
#endif

#endif
