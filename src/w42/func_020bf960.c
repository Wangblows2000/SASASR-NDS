#include <nitro/types.h>

void func_020bf92c(u16 *r, const u16 *a, u32 c, s32 n);

#pragma thumb on
void func_020bf960(u16 *a, s32 n) {
    s32 i;
    for (i = 0; i < n; i++)
        a[i] = ~a[i];
    func_020bf92c(a, a, 1, n);
}
#pragma thumb reset
