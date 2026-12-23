#include <nitro/types.h>

extern u32 OSi_vramExclusive;
extern u16 OSi_vramLockId[];
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
u32 OsCountZeroBits(u32 x);

#pragma thumb on

void OSi_UnlockVram(u32 mask, u16 id) {
    u32 enabled = OS_DisableInterrupts();
    u32 bits = (mask & OSi_vramExclusive) & 0x1ff;
    for (;;) {
        s32 bit = 31 - OsCountZeroBits(bits);
        u32 m;
        if (bit < 0) {
            break;
        }
        m = ~(1 << bit);
        bits &= m;
        if (id == OSi_vramLockId[bit]) {
            OSi_vramLockId[bit] = 0;
            OSi_vramExclusive &= m;
        }
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
