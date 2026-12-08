#include <nitro/types.h>

void func_020bf6c8(void *h);
void func_020bf700(void *h, const void *data, u32 n);
void func_020bf780(void *h, void *out);
void func_020bf01c(void *h);
void func_020bf04c(void *h, const void *data, u32 n);
void func_020bf0cc(void *h, void *out);
u32 func_020e378c(const char *s);

#pragma thumb on
void func_020bd738(void *out, const char *label, u8 *ctx) {
    u8 buf[0x14];
    u8 *h = ctx + 0x348;
    func_020bf6c8(h);
    func_020bf700(h, label, func_020e378c(label));
    func_020bf700(h, ctx, 0x30);
    func_020bf700(h, ctx + 0x34, 0x40);
    func_020bf780(h, buf);
    h = ctx + 0x3fc;
    func_020bf01c(h);
    func_020bf04c(h, ctx, 0x30);
    func_020bf04c(h, buf, 0x14);
    func_020bf0cc(h, out);
}
#pragma thumb reset
