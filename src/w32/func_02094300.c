#include <nitro/types.h>

#pragma thumb on

u32 func_02091898(void);
s32 func_02091c64(u32 id);

void func_02094300(u32 mask) {
    u32 cur = func_02091898();
    u32 diff = cur & (cur ^ mask);
    u8 i;
    if (diff != 0) {
        for (i = 0; i < 0x20; i++) {
            if ((1 << i) & diff) {
                func_02091c64(i);
            }
        }
    }
}

#pragma thumb reset
