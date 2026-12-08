#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

extern u32 data_02129544;
u16 *func_020de7e8(void *arg, u32 idx);
void func_020d1730(u16 *p, u32 idx);

void func_020d1a40(void *arg) {
    u16 i;
    for (i = 0; i < 16; i++) {
        if (*(data_02129600 + i * 0x5d4 + 0x1d52)) {
            *(u16 *)(data_02129600 + i * 0x5d4 + 0x1d4a) = 0;
        }
    }
    data_02129544 = 0;
    for (i = 1; i <= 15; i++) {
        u16 *p = func_020de7e8(arg, i);
        if (p != NULL && *p != 0xffff && *p != 0) {
            func_020d1730(p, i);
        }
    }
}

#pragma thumb reset
