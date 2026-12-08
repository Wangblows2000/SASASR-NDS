#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void func_0207224c(u8 *o);
void func_02071244(void);
BOOL func_020d6d1c(void *p);
void func_020d6cf4(void *p);

void func_02072ed8(void) {
    if (data_0211dc5c.ctx == NULL) {
        return;
    }
    if (data_0211dc5c.obj != NULL) {
        func_0207224c(data_0211dc5c.obj);
    }
    func_02071244();
    if (*(u32 *)(data_0211dc5c.ctx + 0x1188) != 0 && !func_020d6d1c(data_0211dc5c.ctx + 0x111c)) {
        func_020d6cf4(data_0211dc5c.ctx + 0x111c);
    }
    *(s32 *)(data_0211dc5c.ctx + 0x1004) = -7;
}

#pragma thumb reset
