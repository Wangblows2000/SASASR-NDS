#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForSubOBJExtPltt(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[11]) & ~bank;
    gGXState.bank[11] = bank;
    switch (bank) {
    case 0x100:
        *(vu32 *)0x04001000 |= 0x80000000;
        *(vu8 *)0x04000249 = 0x83;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
