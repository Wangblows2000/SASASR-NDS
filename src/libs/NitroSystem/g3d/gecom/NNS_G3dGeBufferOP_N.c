#include <nitro/types.h>
#include <w44/gebuf.h>

#pragma thumb on

void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void MIi_CpuSend32(const void *src, volatile void *dst, u32 size);

static inline void WaitDma(void) {
    if (NNS_G3dGeBuffer.dmaBusy != 0) {
        NNS_G3dGeWaitSendDL();
    }
}

static inline void WaitDma2(W44GeState *st) {
    if (st->dmaBusy != 0) {
        NNS_G3dGeWaitSendDL();
    }
}

void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n) {
    W44GeState *st = &NNS_G3dGeBuffer;
    W44GeBuf *buf = st->buf;
    if (buf != NULL) {
        if (st->dmaBusy != 0) {
            if (buf->count + 1 + n <= 0xc0) {
                u32 idx = buf->count;
                buf->count = idx + 1;
                st->buf->data[idx] = op;
                if (n != 0) {
                    MIi_CpuCopyFast(params, &st->buf->data[st->buf->count], n * 4);
                    st->buf->count += n;
                }
                return;
            }
        }
        if (buf->count != 0) {
            NNS_G3dGeFlushBuffer();
        } else {
            WaitDma();
        }
    } else {
        WaitDma2(st);
    }
    *(vu32 *)0x04000400 = op;
    MIi_CpuSend32(params, (volatile void *)0x04000400, n * 4);
}

#pragma thumb reset
