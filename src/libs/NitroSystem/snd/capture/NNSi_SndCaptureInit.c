/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsThreadCreated[];
extern u8 sCapParam[];

void NNSi_SndCaptureInit(void) {
    *(u32 *)sIsThreadCreated = 0;
    *(u32 *)sCapParam = 0;
}

#pragma thumb reset
