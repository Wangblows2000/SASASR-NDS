#include <nitro/types.h>

u64 func_020d7dd8(void);
u64 _ll_udiv(u64 a, u64 b);

#pragma thumb on
u64 func_0207bf18(void) {
    return _ll_udiv(func_020d7dd8() << 6, 0x82ea);
}
#pragma thumb reset
