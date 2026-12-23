#include <nitro/types.h>

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} UnkMd5_020bf0cc;

extern u8 padding_md5[];

void char_from_long_md5(u8 *out, const u32 *in, u32 len);
void CPSi_md5_calc(UnkMd5_020bf0cc *c, const u8 *in, u32 len);

#pragma thumb on
void CPSi_md5_result(UnkMd5_020bf0cc *c, u8 *out) {
    s32 idx;
    s32 n;
    char_from_long_md5(out, c->count, 8);
    idx = (c->count[0] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    CPSi_md5_calc(c, padding_md5, n);
    CPSi_md5_calc(c, out, 8);
    char_from_long_md5(out, c->state, 0x10);
}
#pragma thumb reset
