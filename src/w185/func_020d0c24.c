#include <nitro/types.h>
void func_020d0b8c(void *a, u16 *r, void *b, void *c);
#pragma thumb on
u16 func_020d0c24(void *a, void *b, void *c) {
    u16 r = 0;
    func_020d0b8c(a, &r, b, c);
    return r;
}
#pragma thumb reset
