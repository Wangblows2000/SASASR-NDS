#include <nitro/types.h>

void func_020d9798(s32 i);
void func_020d9288(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void func_020d90d8(u32 a, u32 b, u32 mask, u32 d) {
    s32 i;
    u32 m = mask;
    for (i = 0; i < 8 && m != 0; i++, m >>= 1) {
        if (m & 1) {
            func_020d9798(i);
        }
    }
    func_020d9288(0xd, a, b, mask, d);
}
#pragma thumb reset
