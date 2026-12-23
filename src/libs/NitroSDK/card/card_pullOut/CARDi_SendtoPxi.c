#include <nitro/types.h>

#pragma thumb on

BOOL PXI_SendWordByFifo(u32 tag, u32 data, u32 err);
void WaitByLoop(s32 n);

void CARDi_SendtoPxi(u32 data, s32 wait) {
    while (PXI_SendWordByFifo(0xe, data, 0) != 0) {
        WaitByLoop(wait);
    }
}

#pragma thumb reset
