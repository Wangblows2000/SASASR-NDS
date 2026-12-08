#include <nitro/types.h>

typedef struct {
    u32 state[5];
    u32 count[2];
    u8 buf[0x40];
} UnkSha1_020bf780;

extern u8 data_0211395c[];

void func_020bf148(u8 *out, const u32 *in, u32 len);
void func_020bf700(UnkSha1_020bf780 *c, const u8 *in, u32 len);

#pragma thumb on
void func_020bf780(UnkSha1_020bf780 *c, u8 *out) {
    s32 idx;
    s32 n;
    func_020bf148(out, c->count, 8);
    idx = (c->count[1] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    func_020bf700(c, data_0211395c, n);
    func_020bf700(c, out, 8);
    func_020bf148(out, c->state, 0x14);
}
#pragma thumb reset
