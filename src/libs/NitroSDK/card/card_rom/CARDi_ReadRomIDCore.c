#include <nitro/types.h>

#pragma thumb on

void CARDi_SetRomOp(u32 hi, u32 lo);

u32 CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(vu32 *)0x040001a4 & 0x00800000)) {
    }
    return *(vu32 *)0x04100010;
}

#pragma thumb reset
