#include <nitro/types.h>

typedef struct {
    u16 cmd;
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} UnkReq_020dfda0;

void *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de1e0(void *req, u32 size);

#pragma thumb on
s32 func_020dfda0(void *cb, u16 a, u16 b, u16 c, u16 d) {
    s32 r;
    UnkReq_020dfda0 req;

    func_020de228();
    r = func_020de274(1, 2);
    if (r != 0) {
        return r;
    }
    func_020de114(0x1e, cb);
    req.cmd = 0x1e;
    req.a = a;
    req.b = b;
    req.c = c;
    req.d = d;
    r = func_020de1e0(&req, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
