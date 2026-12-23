#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForSubOBJ(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[9]) & ~bank;
    gGXState.bank[9] = bank;
    switch (bank) {
    case 0:
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x84;
        break;
    case 0x100:
        *(vu8 *)0x04000249 = 0x82;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
