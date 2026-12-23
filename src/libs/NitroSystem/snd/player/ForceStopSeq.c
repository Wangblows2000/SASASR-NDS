/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_SetPlayerVolume();
s32 SND_StopSeq();
s32 ShutdownPlayer_player();

void ForceStopSeq(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2c) == 2) {
        SND_SetPlayerVolume(*(u8 *)((u8 *)p0 + 0x3c), -723);
    }
    SND_StopSeq(*(u8 *)((u8 *)p0 + 0x3c));
    ShutdownPlayer_player(p0);
}

#pragma thumb reset
