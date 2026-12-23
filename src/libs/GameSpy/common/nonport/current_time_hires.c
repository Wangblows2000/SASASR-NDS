#include <nitro/types.h>

#pragma thumb on

u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);

u64 current_time_hires(void) {
    return _ll_udiv(OS_GetTick() * 64000ULL, 0x82ea);
}

#pragma thumb reset
