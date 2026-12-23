/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 License_Delete();

void Script_DeleteLicense(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if ((u32)t0 < (u32)3) {
        License_Delete((*(u32 *)gGameData + 0x10), t0);
    }
}

#pragma thumb reset
