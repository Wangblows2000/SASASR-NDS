#include <nitro/types.h>

extern char data_021137cc[];
extern char data_021137d4[];

void CPSi_md5_init(void *h);
void CPSi_md5_calc(void *h, const void *data, u32 n);
void CPSi_md5_result(void *h, void *out);
void MI_CpuFill8(void *dst, u8 val, u32 n);

typedef struct {
    u8 md5[0xb0];
    u8 side;
} UnkHash_020bd98c;

typedef struct {
    u8 secret[0x3a4];
    UnkHash_020bd98c h;
} UnkStruct_020bd98c;

#pragma thumb on
void finished_md5(UnkStruct_020bd98c *ctx, u8 *out, u8 flag) {
    u8 pad[0x30];
    UnkHash_020bd98c *h = &ctx->h;
    if ((ctx->h.side ^ flag) != 0)
        CPSi_md5_calc(h->md5, data_021137cc, 4);
    else
        CPSi_md5_calc(h->md5, data_021137d4, 4);
    CPSi_md5_calc(h->md5, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x36, 0x30);
    CPSi_md5_calc(h->md5, pad, 0x30);
    CPSi_md5_result(h->md5, out);
    CPSi_md5_init(h->md5);
    CPSi_md5_calc(h->md5, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x5c, 0x30);
    CPSi_md5_calc(h->md5, pad, 0x30);
    CPSi_md5_calc(h->md5, out, 0x10);
    CPSi_md5_result(h->md5, out);
}
#pragma thumb reset
