#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void AOSS_SetBssDescSsid(u8 *p0, u8 *p1) {
    MIi_CpuClear16(0, ((u8 *)p1 + 0xc), 0x20);
    *(u16 *)((u8 *)p1 + 0xa) = *(u32 *)p0;
    MI_CpuCopy8(((u8 *)p0 + 0x4), ((u8 *)p1 + 0xc), *(u16 *)((u8 *)p1 + 0xa));
}

void AOSS_FillConnection(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p2;
    ((s32 (*)())AOSS_ConvertBssDesc)(p1, ((u8 *)p0 + 0x4), p2);
}

#pragma thumb reset

