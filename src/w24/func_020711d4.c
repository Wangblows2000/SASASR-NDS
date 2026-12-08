#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

extern u8 data_0211bf88[];
void func_020d72a0(void *p);
BOOL func_020d6d1c(void *p);
void func_020d6b04(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void func_020d6da8(void *t);
void func_0207145c(void *arg);

void func_020711d4(void) {
    func_020d72a0(W24_CTX + 0x13d8);
    W24_U32(W24_CTX, 0x13f0) = 0;
    if (W24_U32(W24_CTX, 0x1384) == 0 || func_020d6d1c(W24_CTX + 0x1318)) {
        u8 *c = W24_CTX;
        func_020d6b04(c + 0x1318, func_0207145c, data_0211bf88, c + 0x1000, 0x1000, 0x10);
        func_020d6da8(W24_CTX + 0x1318);
    }
}

#pragma thumb reset
