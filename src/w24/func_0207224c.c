#include <nitro/types.h>

#pragma thumb on

void func_020d72bc(void *p);
void func_020d72f8(void *p);

void func_0207224c(u8 *o) {
    if (o[0x1000] == 0xff) {
        func_020d72bc(o + 0x1c34);
        *(u32 *)(o + 0x1c4c) = 1;
        func_020d72f8(o + 0x1c34);
    }
}

#pragma thumb reset
