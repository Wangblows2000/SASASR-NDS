/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 VEC_Normalize();

s32 Vec_Normalize_Camera(s32 p0) {
    VEC_Normalize(p0, p0);
    return (s32)p0;
}
