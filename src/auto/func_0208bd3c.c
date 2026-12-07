/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];

void func_0208bd3c(u8 *p0, u8 *p1) {
    *(u8 *)p0 = *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90);
    s32 v0 = *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa91);
    if (*(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90) != *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa91)) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    *(u8 *)p1 = v0;
    *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa91) = *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90);
}

#pragma thumb reset
