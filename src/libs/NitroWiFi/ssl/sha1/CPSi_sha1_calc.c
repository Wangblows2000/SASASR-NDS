#include <nitro/types.h>

typedef struct {
    u32 state[5];
    u32 count[2];
    u8 buf[0x40];
} UnkSha1_020bf700;

void MI_CpuCopy8(const void *src, void *dst, u32 n);
void CPSi_sha1_block(UnkSha1_020bf700 *c, const u8 *block);

#pragma thumb on
void CPSi_sha1_calc(UnkSha1_020bf700 *c, const u8 *in, u32 len) {
    u32 idx;
    u32 i;
    u32 part;
    idx = (c->count[1] >> 3) & 0x3f;
    if ((c->count[1] += len << 3) < (len << 3))
        c->count[0]++;
    c->count[0] += len >> 29;
    part = 0x40 - idx;
    if (len >= part) {
        MI_CpuCopy8(in, &c->buf[idx], part);
        idx = 0;
        CPSi_sha1_block(c, c->buf);
        for (i = part; i + 0x3f < len; i += 0x40)
            CPSi_sha1_block(c, &in[i]);
    } else {
        i = 0;
    }
    MI_CpuCopy8(&in[i], &c->buf[idx], len - i);
}
#pragma thumb reset
