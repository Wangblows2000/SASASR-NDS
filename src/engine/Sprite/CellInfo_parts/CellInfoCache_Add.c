#include <nitro/types.h>
#include "engine/Sprite/CellInfo.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void CellInfoCache_Add(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    CellInfoTree_Insert((W10AvlTree *)((u8 *)&sCellInfoTree), (W10AvlNode *)p0);
}

#pragma thumb reset
