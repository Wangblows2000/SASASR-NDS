/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObjectRegistry_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
}

#pragma thumb reset
