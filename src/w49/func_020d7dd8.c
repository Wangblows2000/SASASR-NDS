#include <nitro/types.h>
#include "w49/tick.h"

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);

#pragma thumb on

u64 func_020d7dd8(void) {
    volatile u64 tick;
    volatile u16 lo;
    u32 enabled = func_020d83fc();
    lo = *(volatile u16 *)0x04000100;
    tick = *(volatile u64 *)&data_02129a48.tick & 0x0000ffffffffffffULL;
    if ((*(volatile u32 *)0x04000214 & 8) && !(lo & 0x8000)) {
        tick++;
    }
    func_020d8410(enabled);
    return (tick << 16) | lo;
}

#pragma thumb reset
