/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];

void SaveData_SetStaffTimeBeaten(s32 p0, s32 p1) {
    s32 t0 = *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3));
    *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x56) + ((u32)(s32)p1 >> 3)));
    s32 t1 = *(u32 *)gGameData;
    if (*(u8 *)((u8 *)*(u32 *)gGameData + 0x1410) == 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18), t0, ((u32)(s32)p1 >> 3));
    }
}

#pragma thumb reset
