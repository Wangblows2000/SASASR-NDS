/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_TranslateCommand();

void FSi_RomFatWriteFile(s32 p0, u8 *p1, s32 p2, u8 *p3) {
    s32 t0 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x8) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0xc));
    s32 t1 = *(u32 *)p3;
    if ((u32)t1 > (u32)t0) {
        *(u32 *)p3 = t0;
    }
    *(u32 *)((u8 *)p1 + 0x30) = p2;
    *(u32 *)((u8 *)p1 + 0x34) = t1;
    *(u32 *)((u8 *)p1 + 0x38) = *(u32 *)p3;
    FSi_TranslateCommand(p1, 1, 0);
}

#pragma thumb reset
