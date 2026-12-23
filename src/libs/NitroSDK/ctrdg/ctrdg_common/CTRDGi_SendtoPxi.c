#include <nitro/types.h>

s32 PXI_SendWordByFifo(u32 tag, u32 data, u32 flag);
void WaitByLoop(s32 n);

#pragma thumb on
void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(0xd, data, 0) != 0) {
        WaitByLoop(1);
    }
}
#pragma thumb reset
