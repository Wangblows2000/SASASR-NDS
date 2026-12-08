#include <nitro/types.h>
#include <w44/gebuf.h>

#pragma thumb on

void func_020d5104(const void *src, void *dst, u32 size);
void func_020d50a0(const void *src, volatile void *dst, u32 size);

static inline void WaitDma(void) {
    if (data_02126368.dmaBusy != 0) {
        func_020c6088();
    }
}

static inline void WaitDma2(W44GeState *st) {
    if (st->dmaBusy != 0) {
        func_020c6088();
    }
}

void func_020c6124(u32 op, const u32 *params, u32 n) {
    W44GeState *st = &data_02126368;
    W44GeBuf *buf = st->buf;
    if (buf != NULL) {
        if (st->dmaBusy != 0) {
            if (buf->count + 1 + n <= 0xc0) {
                u32 idx = buf->count;
                buf->count = idx + 1;
                st->buf->data[idx] = op;
                if (n != 0) {
                    func_020d5104(params, &st->buf->data[st->buf->count], n * 4);
                    st->buf->count += n;
                }
                return;
            }
        }
        if (buf->count != 0) {
            func_020c6050();
        } else {
            WaitDma();
        }
    } else {
        WaitDma2(st);
    }
    *(vu32 *)0x04000400 = op;
    func_020d50a0(params, (volatile void *)0x04000400, n * 4);
}

#pragma thumb reset
