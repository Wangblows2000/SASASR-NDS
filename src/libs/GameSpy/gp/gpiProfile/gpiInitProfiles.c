/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gpiProfilesTableFree();
void gpiProfilesTableHash();
void gpiProfilesTableCompare();
s32 TableNew();

s32 gpiInitProfiles(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)((u8 *)t0 + 0x5d0) = 0;
    *(u32 *)((u8 *)t0 + 0x5cc) = 0;
    s32 t1 = TableNew(0x20, 4, (u32)gpiProfilesTableHash, (u32)gpiProfilesTableCompare, (u32)gpiProfilesTableFree);
    *(u32 *)((u8 *)t0 + 0x5c8) = t1;
    s32 v2 = 0;
    if (*(u32 *)((u8 *)t0 + 0x5c8) != 0) {
        v2 = 1;
    }
    return v2;
}

#pragma thumb reset
