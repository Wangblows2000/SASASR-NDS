// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx data_0211eca0;

s32 func_020b4e6c(u32 a, u32 b);
s32 func_020b4fc0(W25WmBuf *a, void (*cb)(void *));
void func_02078370(void *arg);

BOOL func_02078914(void *cb, u8 *buf, u32 size) {
    u32 e = func_020d83fc();
    W25WmBuf *p = (W25WmBuf *)(((u32)buf + 0x53) & ~3);
    u32 q;
    data_0211eca0.f24 = buf;
    data_0211eca0.f8 = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    data_0211eca0.f0 = q;
    q = (q + 0x231f) & ~0x1f;
    data_0211eca0.f20 = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    p->f4 = q;
    data_0211eca0.f8->f8 = (u32)(buf + size) - data_0211eca0.f8->f4;
    data_0211eca0.f8->fc = 0;
    data_0211eca0.f8->f0 = 3;
    data_0211eca0.f1c = cb;
    if (data_0211eca0.f18 == 0) {
        if (func_020b4e6c(data_0211eca0.f0, 0x2300) != 0) {
            func_020d8410(e);
            return FALSE;
        }
        data_0211eca0.f18 = 1;
    }
    if (data_0211eca0.f18 == 1) {
        if (func_020b4fc0(data_0211eca0.f8, func_02078370) != 3) {
            func_020d8410(e);
            return FALSE;
        }
        data_0211eca0.f18 = 4;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
