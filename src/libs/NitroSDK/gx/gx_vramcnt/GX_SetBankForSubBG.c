#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForSubBG(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[8]) & ~bank;
    gGXState.bank[8] = bank;
    switch (bank) {
    case 0:
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x84;
        break;
    case 0x180:
        *(vu8 *)0x04000249 = 0x81;
        /* fallthrough */
    case 0x80:
        *(vu8 *)0x04000248 = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
