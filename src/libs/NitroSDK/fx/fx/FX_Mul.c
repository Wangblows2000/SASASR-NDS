#include <nitro/types.h>
fx32 FX_Mul(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}
