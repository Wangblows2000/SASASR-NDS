/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTrackName[];
s32 STD_CopyString();
extern u8 gGameData[];

void ScriptRace_SetTrack(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 != 0) {
        STD_CopyString(sTrackName, t0);
        *(u32 *)((u8 *)*(u32 *)gGameData + 0xb84) = (u32)sTrackName;
        *(u32 *)((u8 *)*(u32 *)gGameData + 0xbd8) = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
    }
}

#pragma thumb reset
