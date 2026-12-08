#include <nitro/types.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020ca4d0(u32 tag, u32 data, u32 err);

void func_020ca55c(u32 id) {
    volatile u32 cur = *(u32 *)0x02fffc00;
    if (id != cur) {
        u32 en = func_020d83fc();
        func_020ca4d0(0xe, 0x11, 0);
        func_020d8410(en);
    }
}

#pragma thumb reset
