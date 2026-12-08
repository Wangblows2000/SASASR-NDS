#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 src;
    u32 dst;
    u32 pad8[2];
    u32 len;
    u32 cb;
    u32 arg;
} UnkReq_02128e40;

extern u8 data_02128dc0[];
extern UnkReq_02128e40 data_02128e40;
void func_020c9e20(u32 mode, u32 cb, u32 arg);
BOOL func_020c9790(void (*task)(void *), BOOL async);
void func_020c9a2c(void *c);

BOOL func_020c9e58(u32 page, u32 src, u32 dst, u32 cb, u32 arg, BOOL async, u32 len, u32 x, u32 y) {
    func_020c9e20(y == 0 ? 1 : 2, cb, arg);
    *(u32 *)(data_02128dc0 + 0x7c) = page;
    data_02128e40.src = src;
    data_02128e40.dst = dst;
    data_02128e40.len = len;
    data_02128e40.cb = x;
    data_02128e40.arg = y;
    return func_020c9790(func_020c9a2c, async);
}

#pragma thumb reset
