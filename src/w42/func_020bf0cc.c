#include <nitro/types.h>

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} UnkMd5_020bf0cc;

extern u8 data_0211381c[];

void func_020becc4(u8 *out, const u32 *in, u32 len);
void func_020bf04c(UnkMd5_020bf0cc *c, const u8 *in, u32 len);

#pragma thumb on
void func_020bf0cc(UnkMd5_020bf0cc *c, u8 *out) {
    s32 idx;
    s32 n;
    func_020becc4(out, c->count, 8);
    idx = (c->count[0] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    func_020bf04c(c, data_0211381c, n);
    func_020bf04c(c, out, 8);
    func_020becc4(out, c->state, 0x10);
}
#pragma thumb reset
