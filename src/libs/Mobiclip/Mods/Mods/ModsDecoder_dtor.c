/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsDecoder_Shutdown();

s32 ModsDecoder_dtor(s32 p0) {
    ModsDecoder_Shutdown();
    return (s32)p0;
}
