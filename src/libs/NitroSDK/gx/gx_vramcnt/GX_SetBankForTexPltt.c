#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void GX_SetBankForTexPltt(s32 bank) {
    gGXState.lock = (gGXState.lock | gGXState.bank[4]) & ~bank;
    gGXState.bank[4] = bank;
    switch (bank) {
    case 0:
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8b;
    case 0x20:
        *(vu8 *)0x04000245 = 0x83;
        break;
    case 0x40:
        *(vu8 *)0x04000246 = 0x83;
        break;
    case 0x70:
        *(vu8 *)0x04000246 = 0x9b;
    case 0x30:
        *(vu8 *)0x04000245 = 0x93;
    case 0x10:
        *(vu8 *)0x04000244 = 0x83;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState.lock);
}

#pragma thumb reset
