#include <nitro/types.h>

#pragma thumb on

extern u32 data_0211dc58;
void func_020d72a0(void *p);
BOOL func_020d6d1c(void *p);
void func_020d6b04(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void func_020d6da8(void *t);
void func_020723d4(void *arg);

void func_020721c8(u8 *o, u32 prio) {
    *(u32 *)(o + 0x1c4c) = 0;
    func_020d72a0(o + 0x1c34);
    func_020d72a0(o + 0x1a54);
    if (*(u32 *)(o + 0x1018) == 1) {
        data_0211dc58 = 1;
    } else {
        data_0211dc58 = 0;
    }
    if (*(u32 *)(o + 0x1be0) == 0 || func_020d6d1c(o + 0x1b74)) {
        func_020d6b04(o + 0x1b74, func_020723d4, o, o + 0x1000, 0x1000, prio);
        func_020d6da8(o + 0x1b74);
    }
}

#pragma thumb reset
