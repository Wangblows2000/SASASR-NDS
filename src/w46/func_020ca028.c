#include <nitro/types.h>

#pragma thumb on

extern void *data_02129714;
u32 func_020c9fd4(void);
void func_020ca06c(void);
BOOL func_020d7ee4(void);
void func_020d6ec8(u32 ms);

void func_020ca028(u32 mask) {
    if (func_020c9fd4() & mask) {
        func_020ca06c();
        while (!(func_020c9fd4() & 0x20)) {
            if (data_02129714 != 0 && func_020d7ee4()) {
                func_020d6ec8(1);
            }
        }
    }
}

#pragma thumb reset
