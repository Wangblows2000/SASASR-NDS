#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe43c[];
void func_020d86f4(void);

void *func_020c98b8(u32 type) {
    void *r = 0;
    BOOL f = (type & 0x10) != 0;
    type &= ~0x10;
    if (type <= 3) {
        if (!f) {
            r = data_020fe43c;
        } else {
            func_020d86f4();
        }
    }
    return r;
}

#pragma thumb reset
