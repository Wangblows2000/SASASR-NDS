#include <nitro/types.h>

extern char data_021137cc[];
extern char data_021137d4[];

void func_020bf01c(void *h);
void func_020bf04c(void *h, const void *data, u32 n);
void func_020bf0cc(void *h, void *out);
void func_020d5174(void *dst, u8 val, u32 n);

typedef struct {
    u8 md5[0xb0];
    u8 side;
} UnkHash_020bd98c;

typedef struct {
    u8 secret[0x3a4];
    UnkHash_020bd98c h;
} UnkStruct_020bd98c;

#pragma thumb on
void func_020bd98c(UnkStruct_020bd98c *ctx, u8 *out, u8 flag) {
    u8 pad[0x30];
    UnkHash_020bd98c *h = &ctx->h;
    if ((ctx->h.side ^ flag) != 0)
        func_020bf04c(h->md5, data_021137cc, 4);
    else
        func_020bf04c(h->md5, data_021137d4, 4);
    func_020bf04c(h->md5, ctx->secret, 0x30);
    func_020d5174(pad, 0x36, 0x30);
    func_020bf04c(h->md5, pad, 0x30);
    func_020bf0cc(h->md5, out);
    func_020bf01c(h->md5);
    func_020bf04c(h->md5, ctx->secret, 0x30);
    func_020d5174(pad, 0x5c, 0x30);
    func_020bf04c(h->md5, pad, 0x30);
    func_020bf04c(h->md5, out, 0x10);
    func_020bf0cc(h->md5, out);
}
#pragma thumb reset
