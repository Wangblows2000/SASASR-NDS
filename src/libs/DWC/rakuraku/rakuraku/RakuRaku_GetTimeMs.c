#include <nitro/types.h>

u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);

#pragma thumb on
u64 RakuRaku_GetTimeMs(void) {
    return _ll_udiv(OS_GetTick() << 6, 0x82ea);
}
#pragma thumb reset
