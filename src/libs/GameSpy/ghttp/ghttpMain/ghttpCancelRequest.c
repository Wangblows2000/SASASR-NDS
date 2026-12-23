/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiRequestToConnection();
s32 ghiFreeConnection();

void ghttpCancelRequest(void) {
    s32 t0 = ghiRequestToConnection();
    if (t0 != 0) {
        ghiFreeConnection();
    }
}

#pragma thumb reset
