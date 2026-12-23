/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsTopMessageShown_util_common[];

void DWCUtil_InitTopMessage(void) {
    *(u8 *)sIsTopMessageShown_util_common = 0;
}

#pragma thumb reset
