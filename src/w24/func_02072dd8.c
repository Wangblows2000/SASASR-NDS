#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void func_020d5174(void *p, u32 v, u32 n);
void func_020d72a0(void *p);
void func_02072f6c(void);

s32 func_02072dd8(W24Cfg *cfg) {
    W24AllocFn alloc = cfg->alloc;
    if (data_0211dc5c.ctx != NULL) {
        return 4;
    }
    data_0211dc5c.ctx = alloc(0, 0x11f4);
    if (data_0211dc5c.ctx == NULL) {
        return 4;
    }
    func_020d5174(data_0211dc5c.ctx, 0, 0x11f4);
    *(u32 *)(data_0211dc5c.ctx + 0x1004) = 0xfffe7961;
    *(W24Cfg *)(data_0211dc5c.ctx + 0x1108) = *cfg;
    if (data_0211dc5c.obj != NULL) {
        return 4;
    }
    data_0211dc5c.obj = alloc(0, 0x1c50);
    if (data_0211dc5c.obj == NULL) {
        return 4;
    }
    data_0211dc5c.f14 = 0;
    func_020d72a0(data_0211dc5c.ctx + 0x11dc);
    func_02072f6c();
    return 0;
}

#pragma thumb reset
