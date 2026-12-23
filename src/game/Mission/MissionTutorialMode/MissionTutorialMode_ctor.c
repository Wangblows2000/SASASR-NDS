/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionMode_ctor();
extern u8 MissionTutorialMode_vtable[];
extern u8 gGameData[];

s32 MissionTutorialMode_ctor(u8 *p0) {
    MissionMode_ctor();
    *(u32 *)p0 = (u32)MissionTutorialMode_vtable;
    *(u32 *)((u8 *)p0 + 0x214) = 0;
    *(u8 *)((u8 *)*(u32 *)gGameData + 0xbcf) = 0;
    *(u32 *)((u8 *)*(u32 *)gGameData + 0xb10) = 0x1869f;
    return (s32)p0;
}

#pragma thumb reset
