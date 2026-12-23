#include <nitro/types.h>

s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL flag);

#pragma thumb on
void PMi_SendPxiData(u32 word) {
    while (PXI_SendWordByFifo(8, word, 0) != 0) {
    }
}
#pragma thumb reset
