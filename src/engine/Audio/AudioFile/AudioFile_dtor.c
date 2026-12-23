/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void AudioFile_dtor(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x1c) = 0;
    }
}

#pragma thumb reset
