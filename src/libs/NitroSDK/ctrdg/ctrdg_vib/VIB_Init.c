#include <nitro/types.h>

typedef struct {
    u32 initialized;
    void (*cb)(void);  /* 0x04 */
    u32 f8;            /* 0x08 */
} UnkState_020e03b0;

extern UnkState_020e03b0 sIsInitialized_ctrdg_vib;
extern u8 sSleepCallbackInfo_ctrdg_vib[];
extern u8 sPulseEdgeContext_ctrdg_vib[];

BOOL VIB_IsExistPulse(void);
BOOL CTRDGi_IsBitIDAtInit(u32 n);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void CTRDG_SetPulledOutCallback(void (*cb)(void));
void PM_AppendPreSleepCallback(void *p);
void VIBi_PulledOutCallback(void);
void VIBi_PreSleepCallback(void);

#pragma thumb on
BOOL VIB_Init(void) {
    if (sIsInitialized_ctrdg_vib.initialized) {
        return VIB_IsExistPulse();
    }
    sIsInitialized_ctrdg_vib.initialized = TRUE;
    if (CTRDGi_IsBitIDAtInit(2)) {
        MIi_CpuClearFast(0, sPulseEdgeContext_ctrdg_vib, 0x4c);
        CTRDG_SetPulledOutCallback(VIBi_PulledOutCallback);
        sIsInitialized_ctrdg_vib.cb = VIBi_PreSleepCallback;
        sIsInitialized_ctrdg_vib.f8 = 0;
        PM_AppendPreSleepCallback(sSleepCallbackInfo_ctrdg_vib);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
