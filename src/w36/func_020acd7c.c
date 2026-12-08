#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *data;
    s32 f4;
    s32 len;
} Buf_020acd7c;

void func_020e12ac(void *dst, const void *src, u32 n);

void func_020acd7c(Buf_020acd7c *b, s32 off, s32 n) {
    if (off == -1) {
        off = b->len - n;
    }
    func_020e12ac(b->data + off, b->data + off + n, b->len - off - n);
    b->len -= n;
}

#pragma thumb reset
