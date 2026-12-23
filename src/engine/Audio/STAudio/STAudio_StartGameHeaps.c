/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnsSramMemory[];

s32 STAudio_StartGameHeaps(void) {
    s32 t0 = *(u32 *)((u8 *)sOwnsSramMemory + 0x4);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x2c))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x2c));
        return t1;
    }
    return 1;
}

#pragma thumb reset
