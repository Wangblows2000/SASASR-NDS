#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForSubBGExtPltt(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[10]) & ~bank;
    gGXState.bank[10] = bank;
    switch (bank) {
    case 0x80:
        *(vu32 *)0x04001000 |= 0x40000000;
        *(vu8 *)0x04000248 = 0x82;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
