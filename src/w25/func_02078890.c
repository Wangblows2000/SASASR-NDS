// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx data_0211eca0;

BOOL func_02078628(void);
s32 func_020b516c(void *a, void *b, u32 c);

BOOL func_02078890(const void *cfg, const void *opt, u32 arg) {
    u32 e = func_020d83fc();
    data_0211eca0.fc = arg;
    if (opt != NULL) {
        func_020d5208(opt, data_0211eca0.f24, 0x50);
    } else {
        func_020d5174(data_0211eca0.f24, 0, 0x50);
    }
    func_020d5088(cfg, data_0211eca0.f20, 0xc0);
    if (func_02078628() == TRUE) {
        data_0211eca0.f18 = 8;
        func_020d8410(e);
        return TRUE;
    }
    if (data_0211eca0.f18 == 3 && func_020b516c(data_0211eca0.f20, data_0211eca0.f24, data_0211eca0.fc) == 3) {
        data_0211eca0.f18 = 8;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
