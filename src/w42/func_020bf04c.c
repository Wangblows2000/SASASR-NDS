#include <nitro/types.h>

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} UnkMd5_020bf04c;

void func_020d5208(const void *src, void *dst, u32 n);
void func_020bece4(UnkMd5_020bf04c *c, const u8 *block);

#pragma thumb on
void func_020bf04c(UnkMd5_020bf04c *c, const u8 *in, u32 len) {
    u32 idx;
    u32 i;
    u32 part;
    idx = (c->count[0] >> 3) & 0x3f;
    if ((c->count[0] += len << 3) < (len << 3))
        c->count[1]++;
    c->count[1] += len >> 29;
    part = 0x40 - idx;
    if (len >= part) {
        func_020d5208(in, &c->buf[idx], part);
        idx = 0;
        func_020bece4(c, c->buf);
        for (i = part; i + 0x3f < len; i += 0x40)
            func_020bece4(c, &in[i]);
    } else {
        i = 0;
    }
    func_020d5208(&in[i], &c->buf[idx], len - i);
}
#pragma thumb reset
