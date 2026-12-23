/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 VEC_DotProduct();

s32 Vec_Dot_Camera(s32 p0, s32 p1, s32 p2) {
    s32 t0 = VEC_DotProduct(p0, p1);
    return t0;
}
