// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 data_0211ecf0;

BOOL func_02078cd8(void);
s32 func_020b516c(void *a, void *b, u32 c);

BOOL func_02078efc(const void *cfg, const void *opt, u32 arg) {
    u32 e = func_020d83fc();
    data_0211ecf0.f58 = arg;
    if (opt != NULL) {
        func_020d5208(opt, data_0211ecf0.f28, 0x60);
    } else {
        func_020d5174(data_0211ecf0.f28, 0, 0x60);
    }
    func_020d5088(cfg, data_0211ecf0.f4c, 0xc0);
    if (func_02078cd8() == TRUE) {
        data_0211ecf0.f2c = 8;
        func_020d8410(e);
        return TRUE;
    }
    if (data_0211ecf0.f2c == 3 && func_020b516c(data_0211ecf0.f4c, data_0211ecf0.f28, data_0211ecf0.f58) == 3) {
        data_0211ecf0.f2c = 8;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
