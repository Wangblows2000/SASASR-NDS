/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_Alloc();
s32 iSAL1_Streamer_DS_ctor();

void STAudio_CreateStreamer(s32 p0, s32 p1, s32 p2) {
    s32 t0 = Audio_Alloc(0x8220, 1, 0);
    if (t0 != 0) {
        iSAL1_Streamer_DS_ctor(t0, p1, p2, ((s32)((s32)p0 << 0x18) >> 0x18));
    }
}

#pragma thumb reset
