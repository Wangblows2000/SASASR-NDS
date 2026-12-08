// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 data_0211ecf0;
extern u32 data_0211ed74[4];

void func_020790a0(void) {
    u32 e = func_020d83fc();
    s32 i;
    u32 *p;
    data_0211ecf0.f68 = 0;
    data_0211ecf0.f6c = 0;
    for (i = 0, p = data_0211ed74; i < 4; i++) {
        *p++ = 0;
    }
    func_020d8410(e);
}

#pragma thumb reset
