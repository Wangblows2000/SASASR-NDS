/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 MissionTutorialMode_vtable[];
extern u8 gGameData[];
s32 _ZdlPv();

s32 MissionTutorialMode_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionTutorialMode_vtable;
    *(u32 *)((u8 *)*(u32 *)gGameData + 0xb98) = 0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x214);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4), 0);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
