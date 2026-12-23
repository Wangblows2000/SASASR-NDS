#include <nitro/types.h>

extern char data_021137cc[];
extern char data_021137d4[];

void CPSi_sha1_init(void *h);
void CPSi_sha1_calc(void *h, const void *data, u32 n);
void CPSi_sha1_result(void *h, void *out);
void MI_CpuFill8(void *dst, u8 val, u32 n);

typedef struct {
    u8 secret[0x2ec];
    u8 sha[0x168];
    u8 side;
} UnkStruct_020bda1c;

#pragma thumb on
void finished_sha1(UnkStruct_020bda1c *ctx, u8 *out, u8 flag) {
    u8 pad[0x28];
    u8 *h = ctx->sha;
    if ((ctx->side ^ flag) != 0)
        CPSi_sha1_calc(h, data_021137cc, 4);
    else
        CPSi_sha1_calc(h, data_021137d4, 4);
    CPSi_sha1_calc(h, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x36, 0x28);
    CPSi_sha1_calc(h, pad, 0x28);
    CPSi_sha1_result(h, out);
    CPSi_sha1_init(h);
    CPSi_sha1_calc(h, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x5c, 0x28);
    CPSi_sha1_calc(h, pad, 0x28);
    CPSi_sha1_calc(h, out, 0x14);
    CPSi_sha1_result(h, out);
}
#pragma thumb reset
