/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsTopMessageShown_util_common[];
s32 DWCUtilText_DestroyBgCanvasOfScreen();

s32 DWCUtil_ClearTopMessage(void) {
    if (*(u8 *)sIsTopMessageShown_util_common == 0) {
        return 0;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(1);
    *(u8 *)sIsTopMessageShown_util_common = 0;
    return 1;
}

#pragma thumb reset
