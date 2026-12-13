#include <nitro/types.h>
void func_020d0be4(void *a, u32 *r, void *b, void *c);
#pragma thumb on
u32 func_020d0c3c(void *a, void *b, void *c) {
    u32 r = ~0;
    func_020d0be4(a, &r, b, c);
    return ~r;
}
#pragma thumb reset
