#include <nitro/types.h>

typedef struct {
    u16 state;
    u8 _2[0x182 - 2];
    u16 f182;
} UnkWork_020def2c;

typedef struct {
    u32 _0;
    UnkWork_020def2c *work;
} UnkCtx_020def2c;

UnkCtx_020def2c *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);
void func_020d74f4(void *p, u32 size);

#pragma thumb on
s32 func_020def2c(void *cb, u16 mask) {
    UnkCtx_020def2c *c = func_020de228();
    s32 r;

    r = func_020de274(2, 7, 9);
    if (r != 0) {
        return r;
    }
    func_020d74f4(&c->work->f182, 2);
    if (!((c->work->f182 & mask) & 0xfffe)) {
        return 7;
    }
    func_020de114(0xd, cb);
    r = func_020de16c(0xd, 1, mask);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
