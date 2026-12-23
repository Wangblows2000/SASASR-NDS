/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 SaveData_UnlockChallenge();

void Racer_AddTripleShotVictim(s32 p0, s32 p1, s32 p2) {
    if (*(u32 *)((u8 *)p0 + 0x834) == 0) {
        if ((u32)(s32)p2 < (u32)2) {
            if ((s32)p1 != 0) {
                if ((s32)p1 != (s32)p0) {
                    s32 t0 = *(u32 *)((u8 *)((u8 *)p0 + 0xc5c) + ((s32)p2 << 3));
                    if (t0 == 0) {
                        *(u32 *)((u8 *)((u8 *)p0 + 0xc5c) + ((s32)p2 << 3)) = p1;
                        return;
                    }
                    s32 t1 = *(u32 *)((u8 *)((u8 *)p0 + 0xc60) + ((s32)p2 << 3));
                    if (t1 == 0) {
                        *(u32 *)((u8 *)((u8 *)p0 + 0xc60) + ((s32)p2 << 3)) = p1;
                        return;
                    }
                    if (t0 != t1) {
                        if (t0 != (s32)p1) {
                            if (t1 != (s32)p1) {
                                SaveData_UnlockChallenge((*(u32 *)gGameData + 0x174), 0x21, t0, ((s32)p2 << 3));
                            }
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
