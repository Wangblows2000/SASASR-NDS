#include <nitro/types.h>

#pragma thumb on

extern void func_020d649c(u32 mask);
extern void func_020d6360(u32 mask, void (*fn)(void));
extern void func_020390d4(void);
extern u8 data_02114fcc;

void func_02039084(void) {
    u16 old;
    func_020d649c(1);
    old = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | 0x1100;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | 0x1100;
    data_02114fcc = 1;
    func_020d6360(1, func_020390d4);
}

#pragma thumb reset
