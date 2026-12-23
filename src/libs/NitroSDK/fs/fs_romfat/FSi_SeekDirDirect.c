/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_TranslateCommand();

void FSi_SeekDirDirect(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u16 *)((u8 *)p0 + 0x34) = p1;
    *(u32 *)((u8 *)p0 + 0x30) = t0;
    *(u16 *)((u8 *)p0 + 0x36) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    FSi_TranslateCommand(p0, 2, 1);
}

#pragma thumb reset
