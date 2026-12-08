#include <nitro/types.h>

extern char data_021137cc[];
extern char data_021137d4[];

void func_020bf6c8(void *h);
void func_020bf700(void *h, const void *data, u32 n);
void func_020bf780(void *h, void *out);
void func_020d5174(void *dst, u8 val, u32 n);

typedef struct {
    u8 secret[0x2ec];
    u8 sha[0x168];
    u8 side;
} UnkStruct_020bda1c;

#pragma thumb on
void func_020bda1c(UnkStruct_020bda1c *ctx, u8 *out, u8 flag) {
    u8 pad[0x28];
    u8 *h = ctx->sha;
    if ((ctx->side ^ flag) != 0)
        func_020bf700(h, data_021137cc, 4);
    else
        func_020bf700(h, data_021137d4, 4);
    func_020bf700(h, ctx->secret, 0x30);
    func_020d5174(pad, 0x36, 0x28);
    func_020bf700(h, pad, 0x28);
    func_020bf780(h, out);
    func_020bf6c8(h);
    func_020bf700(h, ctx->secret, 0x30);
    func_020d5174(pad, 0x5c, 0x28);
    func_020bf700(h, pad, 0x28);
    func_020bf700(h, out, 0x14);
    func_020bf780(h, out);
}
#pragma thumb reset
