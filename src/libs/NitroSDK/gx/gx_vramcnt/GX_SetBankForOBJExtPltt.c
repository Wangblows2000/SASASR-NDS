#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForOBJExtPltt(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[7]) & ~bank;
    gGXState.bank[7] = bank;
    switch (bank) {
    case 0x20:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000245 = 0x85;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000246 = 0x85;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
