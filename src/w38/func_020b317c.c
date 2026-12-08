#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x4c];
    u8 f4c[4];
} UnkStruct_020b317c;

u32 func_0209be34(const char *name);
s32 func_020b4c28(void *p, u32 addr, u16 port, u32 d, u32 e);

s32 func_020b317c(UnkStruct_020b317c *m, const char *host, u16 port, u32 d, u32 e) {
    return func_020b4c28(m->f4c, func_0209be34(host), (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)), d, e);
}

#pragma thumb reset
