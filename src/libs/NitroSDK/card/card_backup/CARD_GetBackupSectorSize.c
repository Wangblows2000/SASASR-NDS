/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];

s32 CARD_GetBackupSectorSize(void) {
    return *(u32 *)((u8 *)*(u32 *)cardi_common + 0x1c);
}

#pragma thumb reset
