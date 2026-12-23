/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 VEC_Mag();

s32 Vec_GetLength_Camera(s32 p0, s32 p1, s32 p2) {
    s32 t0 = VEC_Mag(p0, p1);
    return t0;
}
