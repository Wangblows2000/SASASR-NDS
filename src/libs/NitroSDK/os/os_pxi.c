#include <nitro/types.h>
#include "libs/NitroSDK/os/os_pxi.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"

#pragma thumb on

s32 OSi_IsResetOccurred(void) {
    return *(u16 *)sIsResetOccurred_os_pxi;
}

void OSi_CommonCallback(s32 p0, s32 p1) {
    if (((u32)((0x7f00 & (s32)p1) << 8) >> 0x10) == 0x10) {
        *(u16 *)sIsResetOccurred_os_pxi = 1;
        return;
    }
    ((s32 (*)())OS_Terminate)(((u32)((0x7f00 & (s32)p1) << 8) >> 0x10), p1);
}

void OSi_SendToPxi(u32 x) {
    while (PXI_SendWordByFifo(0xc, x << 8, FALSE) != 0)
        ;
}
#pragma thumb reset

