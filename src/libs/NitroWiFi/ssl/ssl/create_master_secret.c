#include <nitro/types.h>

extern char data_021137c0[];
extern char data_021137c4[];
extern char data_021137c8[];

void create_ms_sub(void *out, const char *label, u8 *ctx);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
void create_master_secret(u8 *ctx) {
    u8 buf[0x30];
    create_ms_sub(buf, data_021137c0, ctx);
    create_ms_sub(buf + 0x10, data_021137c4, ctx);
    create_ms_sub(buf + 0x20, data_021137c8, ctx);
    MI_CpuCopy8(buf, ctx, 0x30);
}
#pragma thumb reset
