#include <nitro/types.h>

s32 func_020da36c(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg);
void func_020da268(s32 result, void *arg, void *st, u32 x);
void func_020d8478(u32 cycles);

#pragma thumb on
void func_020da3bc(const u32 *words, s32 n) {
    volatile u32 result;
    for (;;) {
        result = 0xffff0000;
        while (func_020da36c(words, n, NULL, func_020da268, (void *)&result)) {
            func_020d8478(0x51d23);
        }
        while (result == 0xffff0000) {
            func_020d8478(0x51d23);
        }
        if (result == 0) {
            break;
        }
        func_020d8478(0x51d23);
    }
}
#pragma thumb reset
