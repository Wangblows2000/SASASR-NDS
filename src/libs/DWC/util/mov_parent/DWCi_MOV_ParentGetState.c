/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];

void DWCi_MOV_ParentGetState(u8 *p0, u8 *p1) {
    *(u8 *)p0 = *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90);
    s32 v0 = *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa91);
    if (*(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90) != *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa91)) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    *(u8 *)p1 = v0;
    *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa91) = *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90);
}

#pragma thumb reset
