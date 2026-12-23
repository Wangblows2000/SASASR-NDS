#include <nitro/types.h>

void CPSi_sha1_init(void *h);
void CPSi_sha1_calc(void *h, const void *data, u32 n);
void CPSi_sha1_result(void *h, void *out);
void CPSi_md5_init(void *h);
void CPSi_md5_calc(void *h, const void *data, u32 n);
void CPSi_md5_result(void *h, void *out);
u32 strlen(const char *s);

#pragma thumb on
void create_ms_sub(void *out, const char *label, u8 *ctx) {
    u8 buf[0x14];
    u8 *h = ctx + 0x348;
    CPSi_sha1_init(h);
    CPSi_sha1_calc(h, label, strlen(label));
    CPSi_sha1_calc(h, ctx, 0x30);
    CPSi_sha1_calc(h, ctx + 0x34, 0x40);
    CPSi_sha1_result(h, buf);
    h = ctx + 0x3fc;
    CPSi_md5_init(h);
    CPSi_md5_calc(h, ctx, 0x30);
    CPSi_md5_calc(h, buf, 0x14);
    CPSi_md5_result(h, out);
}
#pragma thumb reset
