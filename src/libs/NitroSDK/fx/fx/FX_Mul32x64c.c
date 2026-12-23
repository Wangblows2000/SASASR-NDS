#include <nitro/types.h>

fx32 FX_Mul32x64c(fx32 a, s64 b) {
    return (fx32)((b * a + 0x80000000LL) >> 32);
}
