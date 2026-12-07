// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
fx32 func_020cd944(fx32 x);
static inline fx32 FX_Mul(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }
void func_01ffed08(fx32 *q) {
    fx32 r;
    int i;
    r = func_020cd944(FX_Mul(q[0], q[0]) + FX_Mul(q[1], q[1]) + FX_Mul(q[2], q[2]));
    for (i = 3; i >= 0; i--) {
        q[i] = FX_Mul(q[i], r);
    }
}
