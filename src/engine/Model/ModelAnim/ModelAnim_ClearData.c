/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ModelAnim_ClearData(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset
