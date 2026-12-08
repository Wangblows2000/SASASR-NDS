#include <nitro/types.h>

#pragma thumb on

void func_020d6d2c(void *q);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
void *func_020c8990(void *list);
void func_020c8c50(void *n);
void func_020c89f0(void *n);

void func_020c9370(u8 *o) {
    for (;;) {
        func_020d6d2c(o + 0x10c0);
        for (;;) {
            void *n;
            func_020d72bc(o + 0x10c8);
            n = func_020c8990(o + 0x10e0);
            if (n == 0) {
                func_020d72f8(o + 0x10c8);
                break;
            }
            func_020c8c50(n);
            func_020c89f0(n);
            func_020d72f8(o + 0x10c8);
        }
    }
}

#pragma thumb reset
