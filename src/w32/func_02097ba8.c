#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

u8 func_02097ba8(void) {
    u8 i;
    for (i = 0; i < 0x9a; i++) {
        if (data_0212061c[i].unk0 == 0) {
            return (u8)(i + 100);
        }
    }
    return 0;
}

#pragma thumb reset
