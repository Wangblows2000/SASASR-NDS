/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsClosingAll_gt2Main[];
void gt2CloseAllConnectionsHardMap();
s32 TableMapSafe();

void gt2CloseAllConnectionsHard(u8 *p0) {
    if (*(u32 *)sIsClosingAll_gt2Main != 1) {
        *(u32 *)sIsClosingAll_gt2Main = 1;
        TableMapSafe(*(u32 *)((u8 *)p0 + 0xc), (u32)gt2CloseAllConnectionsHardMap, 0);
        *(u32 *)sIsClosingAll_gt2Main = 0;
    }
}

#pragma thumb reset
