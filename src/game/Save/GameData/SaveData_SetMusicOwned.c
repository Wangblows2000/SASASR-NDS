/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 SaveData_CheckShopChallenges();

void SaveData_SetMusicOwned(s32 p0, s32 p1) {
    s32 v0;
    if ((s32)p1 < 0x18) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x4a) + ((u32)(s32)p1 >> 3)));
        v0 = t1;
    }
    s32 t2 = *(u32 *)gGameData;
    if (*(u8 *)((u8 *)*(u32 *)gGameData + 0x1410) == 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18))(*(u32 *)((u8 *)t2 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18), v0);
    }
    SaveData_CheckShopChallenges(p0);
}

#pragma thumb reset
