#include <nitro/types.h>

u32 func_020d97ac(u32 a, u32 b, u32 c);
void func_020d9288(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void func_020d9118(u32 a, u32 b, u32 c, u32 d, u32 e) {
    func_020d9288(0x12, a, b, c, func_020d97ac(a, d, e));
}
#pragma thumb reset
