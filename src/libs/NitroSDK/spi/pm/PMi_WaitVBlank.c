#include <nitro/types.h>

#pragma thumb on
void PMi_WaitVBlank(void) {
    volatile u32 old = *(volatile u32 *)0x02fffc3c;
    for (;;) {
        u32 cur = *(volatile u32 *)0x02fffc3c;
        if (old != cur) {
            break;
        }
    }
}
#pragma thumb reset
