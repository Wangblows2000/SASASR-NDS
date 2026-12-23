#include <nitro/types.h>
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct W44GeState W44GeState;

struct W44GeState {
    NNSG3dGeBuffer *buf;
    volatile u32 dmaBusy;
    u32 useAsync;
};

/* geometry command buffer state at NNS_G3dGeBuffer */

#pragma thumb on

static inline void WaitDma(void) {
    if ((*(W44GeState *)NNS_G3dGeBuffer).dmaBusy != 0) {
        NNS_G3dGeWaitSendDL();
    }
}

static inline void WaitDma2(W44GeState *st) {
    if (st->dmaBusy != 0) {
        NNS_G3dGeWaitSendDL();
    }
}

void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n) {
    W44GeState *st = &(*(W44GeState *)NNS_G3dGeBuffer);
    NNSG3dGeBuffer *buf = st->buf;
    if (buf != NULL) {
        if (st->dmaBusy != 0) {
            if (buf->idx + 1 + n <= 0xc0) {
                u32 idx = buf->idx;
                buf->idx = idx + 1;
                st->buf->data[idx] = op;
                if (n != 0) {
                    MIi_CpuCopyFast(params, &st->buf->data[st->buf->idx], n * 4);
                    st->buf->idx += n;
                }
                return;
            }
        }
        if (buf->idx != 0) {
            NNS_G3dGeFlushBuffer();
        } else {
            WaitDma();
        }
    } else {
        WaitDma2(st);
    }
    *(vu32 *)DSREG(0x04000400) = op;
    MIi_CpuSend32(params, (volatile void *)DSREG(0x04000400), n * 4);
}

#pragma thumb reset
