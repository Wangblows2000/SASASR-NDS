#include <nitro/types.h>

extern u32 CTRDGi_EnableFlag;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
BOOL CTRDGi_IsExistingAtInit(void);
void OS_SetDPermissionsForProtectionRegion(u32 mask, u32 value);
void DC_FlushAll(void);
void DC_WaitWriteBufferEmpty(void);
void OS_DisableICacheForProtectionRegion(u32 v);
void OS_DisableDCacheForProtectionRegion(u32 v);
void OS_DisableWriteBufferForProtectionRegion(u32 v);
void OS_EnableICacheForProtectionRegion(u32 v);
void OS_EnableDCacheForProtectionRegion(u32 v);
void OS_EnableWriteBufferForProtectionRegion(u32 v);

#pragma thumb on
void CTRDG_Enable(u32 enable) {
    u32 e = OS_DisableInterrupts();

    CTRDGi_EnableFlag = enable;
    if (CTRDGi_IsExistingAtInit()) {
        OS_SetDPermissionsForProtectionRegion(0xf000, enable ? 0x1000 : 0x5000);
        if (enable) {
            DC_FlushAll();
            DC_WaitWriteBufferEmpty();
            OS_DisableICacheForProtectionRegion(8);
            OS_DisableDCacheForProtectionRegion(8);
            OS_DisableWriteBufferForProtectionRegion(8);
        } else {
            OS_EnableICacheForProtectionRegion(8);
            OS_EnableDCacheForProtectionRegion(8);
            OS_EnableWriteBufferForProtectionRegion(8);
        }
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
