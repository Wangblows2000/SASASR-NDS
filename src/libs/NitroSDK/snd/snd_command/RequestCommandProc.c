#include <nitro/types.h>

s32 PXI_SendWordByFifo(u32 cmd, u32 data, u32 x);

#pragma thumb on
void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {
    }
}
#pragma thumb reset
