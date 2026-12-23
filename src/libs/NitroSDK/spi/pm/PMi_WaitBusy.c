#include <nitro/types.h>

extern volatile u32 data_0212b70c;
extern volatile u32 sWaitBusyFlags_pm;
u32 OS_GetProcMode(void);
u32 OS_GetCpsrIrq(void);
void PXIi_HandlerRecvFifoNotEmpty(void);

#define REG_IME_020da214 (*(volatile u16 *)0x04000208)

#pragma thumb on
void PMi_WaitBusy(void) {
    volatile u32 *cnt = &data_0212b70c;
    while (*cnt != 0) {
        if (((sWaitBusyFlags_pm & 2) && OS_GetProcMode() == 0x12) ||
            ((sWaitBusyFlags_pm & 4) && OS_GetCpsrIrq() == 0x80) ||
            ((sWaitBusyFlags_pm & 8) && REG_IME_020da214 == 0)) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
#pragma thumb reset
