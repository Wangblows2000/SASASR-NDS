#include <nitro/types.h>
void func_020d0b38(void *a, u8 *r, void *b, void *c);
#pragma thumb on
u8 func_020d0c0c(void *a, void *b, void *c) {
    u8 r = 0;
    func_020d0b38(a, &r, b, c);
    return r;
}
#pragma thumb reset
