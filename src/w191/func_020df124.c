#include <nitro/types.h>

typedef struct {
    u16 cmd;
    u16 _2;
    u8 param[0x1c];
} UnkReq_020df124;

void *func_020de228(void);
s32 func_020de234(void);
void func_020de114(u32 cmd, void *cb);
s32 func_020de1e0(void *req, u32 size);
void func_020d5074(u32 data, void *dst, u32 size);
void func_020d5088(const void *src, void *dst, u32 size);

#pragma thumb on
s32 func_020df124(void *cb, const void *param) {
    s32 r;
    UnkReq_020df124 req;

    func_020de228();
    r = func_020de234();
    if (r != 0) {
        return r;
    }
    func_020de114(0x23, cb);
    func_020d5074(0, &req, 0x20);
    req.cmd = 0x23;
    func_020d5088(param, req.param, 0x1c);
    r = func_020de1e0(&req, 0x20);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
