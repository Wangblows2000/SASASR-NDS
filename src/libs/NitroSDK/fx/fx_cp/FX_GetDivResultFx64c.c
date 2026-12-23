#include <nitro/types.h>
#pragma thumb on
u64 FX_GetDivResultFx64c(void) {
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    return *(u64 *)0x040002a0;
}
#pragma thumb reset
