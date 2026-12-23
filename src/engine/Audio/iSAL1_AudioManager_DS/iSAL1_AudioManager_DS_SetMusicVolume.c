/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void iSAL1_AudioManager_DS_SetMusicVolume(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x93) = p1;
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x68))(p0, *(u16 *)((u8 *)p0 + 0x218));
}

#pragma thumb reset
