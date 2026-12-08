#include <nitro/types.h>

#pragma thumb on

void func_020d6b04(void *thread, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void func_020c9370(void *arg);
void func_020c01fc(void *list, u32 ofs);
void func_020d72a0(void *m);
void func_020d6da8(void *thread);

void func_020c8900(u8 *o, u32 prio) {
    func_020d6b04(o, func_020c9370, o, o + 0x10c0, 0x1000, prio);
    func_020c01fc(o + 0x10e0, 0);
    func_020d72a0(o + 0x10c8);
    *(u32 *)(o + 0x10c4) = 0;
    *(u32 *)(o + 0x10c0) = 0;
    func_020d6da8(o);
}

#pragma thumb reset
