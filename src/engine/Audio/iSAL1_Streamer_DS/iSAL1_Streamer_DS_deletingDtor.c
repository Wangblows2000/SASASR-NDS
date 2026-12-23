/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioFile_dtor();
s32 iSAL1_Streamer_dtorBase();
s32 _ZdlPv();

s32 iSAL1_Streamer_DS_deletingDtor(s32 p0) {
    AudioFile_dtor(((u8 *)p0 + 0x94));
    iSAL1_Streamer_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
