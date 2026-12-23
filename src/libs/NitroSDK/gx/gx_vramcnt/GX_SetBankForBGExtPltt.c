#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForBGExtPltt(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[6]) & ~bank;
    gGXState.bank[6] = bank;
    switch (bank) {
    case 0x10:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000244 = 0x84;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000246 = 0x8c;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8c;
    case 0x20:
        *(vu8 *)0x04000245 = 0x84;
        *(vu32 *)0x04000000 |= 0x40000000;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
