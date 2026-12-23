/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnsSramMemory[];
s32 STAudio_FindSounder();

s32 STAudio_Stop(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sOwnsSramMemory + 0x4);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = STAudio_FindSounder(p0, t0);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x38))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x38));
    }
    return 1;
}

#pragma thumb reset
