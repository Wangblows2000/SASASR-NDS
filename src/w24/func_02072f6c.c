#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

BOOL func_020d6d1c(void *p);
void func_020d6b04(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void func_020d6da8(void *t);
void func_02072fc0(void *arg);

void func_02072f6c(void) {
    if (*(u32 *)(data_0211dc5c.ctx + 0x1188) == 0 || func_020d6d1c(data_0211dc5c.ctx + 0x111c)) {
        u8 *c = data_0211dc5c.ctx;
        func_020d6b04(c + 0x111c, func_02072fc0, c, c + 0x1000, 0x1000, 0x10);
        func_020d6da8(data_0211dc5c.ctx + 0x111c);
    }
}

#pragma thumb reset
