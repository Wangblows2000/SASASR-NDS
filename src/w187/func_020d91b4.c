#include <nitro/types.h>

void func_020d9288(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void func_020d91b4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j) {
    func_020d9288(0xe, i << 16 | a, c, g << 24 | h << 22 | f, d << 26 | b << 24 | j << 16 | e);
}
#pragma thumb reset
