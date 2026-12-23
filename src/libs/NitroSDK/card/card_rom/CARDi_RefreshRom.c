#include <nitro/types.h>

#pragma thumb on

extern void *OSi_IsThreadInitialized;
u32 CARDi_ReadRomStatusCore(void);
void CARDi_RefreshRomCore(void);
BOOL OS_IsAlarmAvailable(void);
void OS_Sleep(u32 ms);

void CARDi_RefreshRom(u32 mask) {
    if (CARDi_ReadRomStatusCore() & mask) {
        CARDi_RefreshRomCore();
        while (!(CARDi_ReadRomStatusCore() & 0x20)) {
            if (OSi_IsThreadInitialized != 0 && OS_IsAlarmAvailable()) {
                OS_Sleep(1);
            }
        }
    }
}

#pragma thumb reset
