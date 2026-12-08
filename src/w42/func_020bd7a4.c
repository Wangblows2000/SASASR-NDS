#include <nitro/types.h>

extern char data_021137c0[];
extern char data_021137c4[];
extern char data_021137c8[];

void func_020bd738(void *out, const char *label, u8 *ctx);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on
void func_020bd7a4(u8 *ctx) {
    u8 buf[0x30];
    func_020bd738(buf, data_021137c0, ctx);
    func_020bd738(buf + 0x10, data_021137c4, ctx);
    func_020bd738(buf + 0x20, data_021137c8, ctx);
    func_020d5208(buf, ctx, 0x30);
}
#pragma thumb reset
