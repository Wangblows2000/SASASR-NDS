#include <nitro/types.h>

u64 func_020cdd78(u64 x) {
    u32 x2;
    u64 t;

    if (x == (1ULL << 32)) {
        return 0xb504f334ULL;
    }
    x2 = (u32)((x * x) >> 32);
    t = (1ULL << 32) - ((x2 * 0x02317888ULL) >> 32);
    t = (1ULL << 32) - ((t * ((x2 * 0x03c2857cULL) >> 32)) >> 32);
    t = (1ULL << 32) - ((t * ((x2 * 0x07e54b84ULL) >> 32)) >> 32);
    t = 0xc90fdaa2ULL - ((t * ((x2 * 0x14abbce6ULL) >> 32)) >> 32);
    return (t * x) >> 32;
}
