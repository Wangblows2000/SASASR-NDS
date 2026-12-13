#include <nitro/types.h>

typedef struct {
    u8 _0[0x10];
    u32 f10;
} UnkWork_020df31c;

typedef struct {
    u32 _0;
    UnkWork_020df31c *work;
} UnkCtx_020df31c;

UnkCtx_020df31c *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);
void func_020d74f4(void *p, u32 size);
void func_020d7510(void *p, u32 size);
void func_020d5208(const void *src, void *dst, u32 size);

#pragma thumb on
s32 func_020df31c(void *cb, const u8 *mac, void *buf, u32 size) {
    UnkCtx_020df31c *c = func_020de228();
    s32 r;
    u32 m[2];

    r = func_020de274(1, 11);
    if (r != 0) {
        return r;
    }
    func_020d74f4(&c->work->f10, 4);
    if (c->work->f10 == 0) {
        return 3;
    }
    if (size > 0x5e4) {
        return 6;
    }
    func_020d7510(buf, size);
    func_020de114(0x12, cb);
    func_020d5208(mac, m, 6);
    r = func_020de16c(0x12, 4, m[0], m[1], buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
