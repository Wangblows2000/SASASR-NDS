#include <nitro/types.h>

#pragma thumb on

extern u8 data_02122150[];
s32 func_020d6d1c(void *t);
void func_020bbe74(void);
void func_020d6d2c(void *q);

void func_020bbf18(void) {
    while (func_020d6d1c(data_02122150) == 0) {
        func_020bbe74();
        func_020d6d2c(0);
    }
}

#pragma thumb reset
