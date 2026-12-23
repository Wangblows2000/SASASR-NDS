#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot sExtPlttLoad_gx_load2d;
s32 GX_ResetBankForBGExtPltt(void);

void GX_BeginLoadBGExtPltt(void) {
    s32 bank = GX_ResetBankForBGExtPltt();
    sExtPlttLoad_gx_load2d.bank = bank;
    switch (bank) {
    case 0:
        break;
    case 0x10:
        sExtPlttLoad_gx_load2d.addr = 0x06880000;
        sExtPlttLoad_gx_load2d.offset = 0;
        break;
    case 0x40:
        sExtPlttLoad_gx_load2d.addr = 0x06894000;
        sExtPlttLoad_gx_load2d.offset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        sExtPlttLoad_gx_load2d.addr = 0x06890000;
        sExtPlttLoad_gx_load2d.offset = 0;
        break;
    }
}

#pragma thumb reset
