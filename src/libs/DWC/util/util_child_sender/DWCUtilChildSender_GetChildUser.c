/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_child_sender[];

s32 DWCUtilChildSender_GetChildUser(void) {
    return (*(u32 *)sWork_util_child_sender + 0x1e280);
}

#pragma thumb reset
