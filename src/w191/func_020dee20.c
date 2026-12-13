#include <nitro/types.h>

typedef struct {
    u8 _0[0x14c];
    u32 f14c;
    u16 f150;
} UnkWork_020dee20;

typedef struct {
    u16 cmd;
    u16 *buf;
    u8 data[0x18];
    u32 f20;
    u16 f24;
    u16 f26;
} UnkReq_020dee20;

UnkWork_020dee20 *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de1e0(void *req, u32 size);
void func_020d7510(void *p, u32 size);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d5174(void *dst, u32 v, u32 size);

#pragma thumb on
s32 func_020dee20(void *cb, u16 *buf, void *data, u32 a, u16 b) {
    s32 r;
    UnkWork_020dee20 *w;
    UnkReq_020dee20 req;

    r = func_020de274(1, 2);
    if (r != 0) {
        return r;
    }
    if (buf == NULL) {
        return 6;
    }
    func_020d7510(buf, *buf * 2);
    w = func_020de228();
    w->f150 = 0;
    w->f14c = 0;
    func_020de114(0xc, cb);
    req.cmd = 0xc;
    req.buf = buf;
    if (data != NULL) {
        func_020d5208(data, req.data, 0x18);
    } else {
        func_020d5174(req.data, 0, 0x18);
    }
    req.f20 = a;
    req.f26 = b;
    r = func_020de1e0(&req, 0x28);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
