/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsDecoder_GetSamplesPerBlock(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x20) == 0) {
        return 0;
    }
    return ((*(u32 *)((u8 *)p0 + 0x28) != 0) ? 0x80 : 0x100);
}
