#include <nitro/types.h>
BOOL OSi_IsResetOccurred(void);
void OSi_ReloadRomData(u32 arg);
void OSi_DoBoot(void);
void OSi_DoResetSystem(void) {
    while (!OSi_IsResetOccurred()) {
    }
    *(vu16 *)0x04000208 = 0;
    OSi_ReloadRomData(0);
    OSi_DoBoot();
}
