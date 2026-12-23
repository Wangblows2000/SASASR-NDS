#include <nitro/types.h>

#pragma thumb on

void GXi_NopClearFifo128_(volatile void *p);

void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_((volatile void *)0x04000400);
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
}

#pragma thumb reset
