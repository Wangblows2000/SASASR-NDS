#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a5d7c;

void func_020e12ac(void *dst, const void *src, s32 n);

int func_020a5d7c(void *p, Buf_020a5d7c *b) {
    s32 n;
    if (b == 0 || b->data == 0 || (n = b->pos) == 0)
        return 0;
    if ((b->len -= n) != 0)
        func_020e12ac(b->data, b->data + n, b->len);
    b->data[b->len] = 0;
    b->pos = 0;
    return 0;
}

#pragma thumb reset
