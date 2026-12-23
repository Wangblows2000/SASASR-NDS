#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

/* maps VRAM bank C and/or D (4, 8) to the ARM7 */
void GX_SetBankForARM7(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[2]) & ~bank;
    gGXState.bank[2] = bank;
    switch (bank) {
    case 12:
        *(vu8 *)0x04000243 = 0x8a;
        *(vu8 *)0x04000242 = 0x82;
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x82;
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x82;
        break;
    case 0:
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
