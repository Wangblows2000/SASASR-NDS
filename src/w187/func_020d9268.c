#include <nitro/types.h>

void func_020d9288(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void func_020d9268(u32 a, u32 b, u32 c, u32 d, u32 e) {
    func_020d9288(7, a | (e << 24), b, c, d);
}
#pragma thumb reset
