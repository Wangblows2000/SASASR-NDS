/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsFileStream_Free();

s32 ModsFileStream_deletingDtor(s32 p0) {
    ModsFileStream_Free();
    return (s32)p0;
}
