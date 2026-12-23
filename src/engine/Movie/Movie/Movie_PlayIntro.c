/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107f50[];
s32 Movie_Play();

void Movie_PlayIntro(void) {
    Movie_Play(data_02107f50, 1);
}

#pragma thumb reset
