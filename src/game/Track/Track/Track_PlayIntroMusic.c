/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 STAudio_GetManager();

void Track_PlayIntroMusic(void) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 != 3) {
        s32 t1 = STAudio_GetManager();
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x60))(t1, 0x22);
    }
}

#pragma thumb reset
