// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 data_0211ecf0;
extern void *data_0211ed70;

s32 func_020b4e6c(u32 a, u32 b);
s32 func_020b4fc0(W25WmBuf *a, void (*cb)(void *));
void func_020789cc(void *arg);

BOOL func_02078f80(void *cb, u8 *buf, u32 size) {
    u32 e = func_020d83fc();
    W25WmBuf *p = (W25WmBuf *)(((u32)buf + 0x63) & ~3);
    u32 q;
    data_0211ecf0.f28 = buf;
    data_0211ecf0.f8 = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    data_0211ecf0.f3c = q;
    q = (q + 0x231f) & ~0x1f;
    data_0211ecf0.f4c = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    p->f4 = q;
    data_0211ecf0.f8->f8 = (u32)(buf + size) - data_0211ecf0.f8->f4;
    data_0211ecf0.f8->fc = 0;
    data_0211ecf0.f8->f0 = 3;
    data_0211ed70 = cb;
    if (data_0211ecf0.f2c == 0) {
        if (func_020b4e6c(data_0211ecf0.f3c, 0x2300) != 0) {
            func_020d8410(e);
            return FALSE;
        }
        data_0211ecf0.f2c = 1;
    }
    if (data_0211ecf0.f2c == 1) {
        if (func_020b4fc0(data_0211ecf0.f8, func_020789cc) != 3) {
            func_020d8410(e);
            return FALSE;
        }
        data_0211ecf0.f2c = 4;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
