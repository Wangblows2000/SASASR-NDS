#include <nitro/types.h>
s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL flag);
#pragma thumb on
void OSi_SendToPxi(u32 x) {
    while (PXI_SendWordByFifo(0xc, x << 8, FALSE) != 0)
        ;
}
#pragma thumb reset
