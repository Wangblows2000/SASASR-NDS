/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

void Vec_ctorAll_Camera(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}
