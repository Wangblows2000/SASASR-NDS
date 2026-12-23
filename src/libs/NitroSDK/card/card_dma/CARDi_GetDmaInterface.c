#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe43c[];
void OS_Terminate(void);

void *CARDi_GetDmaInterface(u32 type) {
    void *r = 0;
    BOOL f = (type & 0x10) != 0;
    type &= ~0x10;
    if (type <= 3) {
        if (!f) {
            r = data_020fe43c;
        } else {
            OS_Terminate();
        }
    }
    return r;
}

#pragma thumb reset
