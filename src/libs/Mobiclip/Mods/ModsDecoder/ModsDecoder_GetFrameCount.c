/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsDecoder_GetFrameCount(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0xc);
}
