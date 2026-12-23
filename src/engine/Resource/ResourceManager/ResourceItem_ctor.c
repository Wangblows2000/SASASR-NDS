/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ResourceItem_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
    *(u32 *)((u8 *)p0 + 0x4) = -1;
}

#pragma thumb reset
