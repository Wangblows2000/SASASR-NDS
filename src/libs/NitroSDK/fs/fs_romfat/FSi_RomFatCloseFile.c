/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_TranslateCommand();

s32 FSi_RomFatCloseFile(s32 p0, u8 *p1) {
    s32 t0 = FSi_TranslateCommand(p1, 8, 1);
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = (*(u32 *)((u8 *)p1 + 0xc) & ~0x30);
    return t0;
}

#pragma thumb reset
