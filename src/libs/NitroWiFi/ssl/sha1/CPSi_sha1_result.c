#include <nitro/types.h>

typedef struct {
    u32 state[5];
    u32 count[2];
    u8 buf[0x40];
} UnkSha1_020bf780;

extern u8 padding_sha1[];

void char_from_long_sha1(u8 *out, const u32 *in, u32 len);
void CPSi_sha1_calc(UnkSha1_020bf780 *c, const u8 *in, u32 len);

#pragma thumb on
void CPSi_sha1_result(UnkSha1_020bf780 *c, u8 *out) {
    s32 idx;
    s32 n;
    char_from_long_sha1(out, c->count, 8);
    idx = (c->count[1] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    CPSi_sha1_calc(c, padding_sha1, n);
    CPSi_sha1_calc(c, out, 8);
    char_from_long_sha1(out, c->state, 0x14);
}
#pragma thumb reset
