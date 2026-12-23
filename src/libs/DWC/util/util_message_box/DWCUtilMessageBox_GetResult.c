/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_message_box[];

s32 DWCUtilMessageBox_GetResult(void) {
    return *(s8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1b);
}

#pragma thumb reset
