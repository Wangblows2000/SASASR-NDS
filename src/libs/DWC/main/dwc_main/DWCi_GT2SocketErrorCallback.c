/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2GetSocketSOCKET();
s32 GOAGetLastError();
extern u8 sWork_dwc_main[];
s32 DWCi_SetError();

void DWCi_GT2SocketErrorCallback(void) {
    gt2GetSocketSOCKET();
    s32 t0 = GOAGetLastError();
    *(u32 *)sWork_dwc_main = t0;
    DWCi_SetError(9, 0xfffe8515);
    *(u32 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) = 0;
}

#pragma thumb reset
