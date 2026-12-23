/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_child_sender[];

s32 DWCUtilChildSender_IsStopped(void) {
    if (*(u32 *)sWork_util_child_sender == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
