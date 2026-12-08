#include <nitro/types.h>
#include "w49/tick.h"

void func_020d644c(u32 idx, void (*func)(void), u32 arg);

#pragma thumb on

void func_020d7d98(void) {
    data_02129a48.tick++;
    if (data_02129a48.needReset) {
        *(volatile u16 *)0x04000102 = 0;
        *(volatile u16 *)0x04000100 = 0;
        *(volatile u16 *)0x04000102 = 0xc1;
        data_02129a48.needReset = FALSE;
    }
    func_020d644c(0, func_020d7d98, 0);
}

#pragma thumb reset
