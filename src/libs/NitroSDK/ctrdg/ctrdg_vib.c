#include <nitro/types.h>
#include "libs/NitroSDK/ctrdg/ctrdg_vib.h"
#include "libs/NitroSDK/ctrdg/ctrdg_common.h"
#include "libs/NitroSDK/ctrdg/ctrdg_proc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/spi/pm.h"

typedef struct UnkState_020e0408 UnkState_020e0408;

struct UnkState_020e0408 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 pad[0xc];
    u32 f3c;
    u32 f40;
    u32 f44;
};

#pragma thumb on
BOOL VIB_Init(void) {
    if (sIsInitialized_ctrdg_vib.initialized) {
        return ((BOOL (*)(void))VIB_IsExistPulse)();
    }
    sIsInitialized_ctrdg_vib.initialized = TRUE;
    if (CTRDGi_IsBitIDAtInit(2)) {
        MIi_CpuClearFast(0, sPulseEdgeContext_ctrdg_vib, 0x4c);
        CTRDG_SetPulledOutCallback((s32)VIBi_PulledOutCallback);
        sIsInitialized_ctrdg_vib.cb = VIBi_PreSleepCallback;
        sIsInitialized_ctrdg_vib.f8 = 0;
        PM_AppendPreSleepCallback((s32)sSleepCallbackInfo_ctrdg_vib);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset

#pragma optimization_level 2
#pragma opt_common_subs off
#pragma thumb on
void VIB_StartPulse(VIBPulseState *p)
{
    u32 i;
    u32 j;
    u32 v;

    if (!((BOOL (*)(void))VIB_IsExistPulse)()) {
        return;
    }
    VIB_StopPulse();
    for (i = 0; i < p->pulse_num; i++) {
        if (p->on_time[i] == 0 || p->on_time[i] > 15) {
            return;
        }
    }
    for (i = 0; i < p->pulse_num - 1; i++) {
        if (p->off_time[i] == 0 || p->on_time[i] > p->off_time[i]) {
            return;
        }
    }
    if (p->rest_time < 15) {
        return;
    }
    v = p->rest_time;
    v = v * 0x82ea >> 6;
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f8 = v / 10 - 0x13;
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f40 = p->repeat_num;
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f44 = 0;
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f0 = 0;
    for (j = 0; j < 6; j++) {
        v = p->on_time[j];
        v = v * 0x82ea >> 6;
        data_0212c48c[j] = v / 10 - 0x13;
        v = p->off_time[j];
        v = v * 0x82ea >> 6;
        data_0212c4a4[j] = v / 10 - 0x13;
    }
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f4 = p->pulse_num * 2 - 1;
    (*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib).f3c = 1;
    VIBi_PulseEdgeUpdate((u8 *)&(*(UnkState_020e0408 *)sPulseEdgeContext_ctrdg_vib));
}
#pragma thumb reset
#pragma optimization_level reset
#pragma opt_common_subs reset

#pragma thumb on

void VIB_StopPulse(void) {
    if (*(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x3c) != 0) {
        *(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x3c) = 0;
        ((s32 (*)())VIBi_PulseEdgeUpdate)(sPulseEdgeContext_ctrdg_vib, 0);
    }
}

void VIB_IsExistPulse(void) {
    CTRDG_IsBitID(2);
}

s32 VIBi_PulledOutCallback(void) {
    VIB_StopPulse();
    s32 t0 = *(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x48);
    if (t0 != 0) {
        ((s32 (*)())t0)(t0);
    }
    return 0;
}

void VIBi_PulseEdgeUpdate(u8 *p0) {
    DC_FlushRange(p0, 0x4c);
    if (*(u32 *)((u8 *)p0 + 0x3c) == 1) {
        CTRDG_SendToARM7((s32)p0);
        return;
    }
    CTRDG_SendToARM7(0);
}

void VIBi_PreSleepCallback(void) {
    VIB_StopPulse();
}

#pragma thumb reset

