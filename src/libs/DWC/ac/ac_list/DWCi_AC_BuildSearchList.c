#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

void MIi_CpuClear32(u32 val, void *dst, u32 n);
u8 DWCi_AC_BuildBroadcastSsidList(u8 *o);
u8 DWCi_AC_CountDirectedAps(void);
u8 DWCi_AC_FindDirectedAp(u8 *o);
u8 DWCi_AC_BuildHiddenSsidList(u8 *o);

BOOL DWCi_AC_BuildSearchList(s32 mode) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    switch (mode) {
    case 0:
        MIi_CpuClear32(0, o + 0x300, 0x144);
        o[0xd10] = DWCi_AC_BuildBroadcastSsidList(o);
        break;
    case 1:
        o[0xd10] = DWCi_AC_CountDirectedAps();
        o[0xd0f] = DWCi_AC_FindDirectedAp(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    case 2:
        MIi_CpuClear32(0, o + 0x300, 0x144);
        o[0xd0f] = 0;
        o[0xd10] = DWCi_AC_BuildHiddenSsidList(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
