#include <nitro/types.h>

#pragma thumb on

void GX_SetBankForLCDC(u32);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void GX_DisableBankForLCDC(void);

void DWCUtilVram_ClearAll(void) {
    GX_SetBankForLCDC(0x1f3);
    MIi_CpuClearFast(0, (void *)0x06800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06880000, 0x24000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0x200, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}

#pragma thumb reset
