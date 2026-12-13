#include <nitro/types.h>

typedef struct {
    u8 _0[0x10];
    u32 f10;
} UnkWork_020df2b4;

typedef struct {
    u32 _0;
    UnkWork_020df2b4 *work;
} UnkCtx_020df2b4;

UnkCtx_020df2b4 *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);
void func_020d74f4(void *p, u32 size);
void func_020d7510(void *p, u32 size);

#pragma thumb on
s32 func_020df2b4(void *cb, void *buf, u32 size) {
    UnkCtx_020df2b4 *c = func_020de228();
    s32 r;

    r = func_020de274(1, 8);
    if (r != 0) {
        return r;
    }
    func_020d74f4(&c->work->f10, 4);
    if (c->work->f10 == 1) {
        return 3;
    }
    if (size < 0x10) {
        return 6;
    }
    if (buf == NULL) {
        return 6;
    }
    func_020d7510(buf, size);
    func_020de114(0x11, cb);
    r = func_020de16c(0x11, 2, buf, size);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
