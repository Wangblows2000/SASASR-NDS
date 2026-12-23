#include <nitro/types.h>
#pragma thumb on
extern u32 kRivals[];
extern u32 data_020ec3f8[];
u32 Character_GetRival(u32 a) {
    u32 i;
    for (i = 0; i < 20; i++) {
        if (a == kRivals[i * 2]) return data_020ec3f8[i * 2];
    }
    return 0;
}
#pragma thumb reset
