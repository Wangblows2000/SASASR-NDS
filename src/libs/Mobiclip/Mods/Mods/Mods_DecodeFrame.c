/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsDecoder_DecodeFrame();

s32 Mods_DecodeFrame(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_DecodeFrame(p0);
    return (t0 == 1);
}
