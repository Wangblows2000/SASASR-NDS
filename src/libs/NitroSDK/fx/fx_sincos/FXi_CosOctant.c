#include <nitro/types.h>

u64 FXi_CosOctant(u64 x) {
    u32 t;
    u64 r;
    if (x == 0x100000000ULL) {
        return 0xb504f334ULL;
    }
    t = (u32)((x * x) >> 32);
    r = 0x100000000ULL - (((u64)t * 0x02d1e41dULL) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x054387adULL) >> 32)) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x0d28d331ULL) >> 32)) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x4ef4f327ULL) >> 32)) >> 32);
    return r;
}
