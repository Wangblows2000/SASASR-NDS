/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202c8[];
s32 func_020cda84();
s32 func_02089254();
extern u8 data_020fd940[];
extern u8 data_020fd93e[];
extern u8 data_020fd942[];
extern u8 data_020fd93c[];
s32 func_0207c9d0();

void func_02080804(s32 p0) {
    s32 v0 = (s32)p0;
    s32 v1;
    if ((s32)p0 == 1) {
        v0 = (*(u8 *)data_021202c8 + 0x2);
        v1 = (s32)data_021202c8;
    } else {
        v0 = (*(u8 *)data_021202c8 + 0x1);
        v1 = (s32)data_021202c8;
    }
    s32 t2 = func_020cda84(v0, 3);
    *(u8 *)v1 = t2;
    func_02089254(8);
    func_0207c9d0(*(u16 *)((u8 *)data_020fd93c + (*(u8 *)data_021202c8 << 3)), *(u16 *)((u8 *)data_020fd940 + (*(u8 *)data_021202c8 << 3)), *(u16 *)((u8 *)data_020fd93e + (*(u8 *)data_021202c8 << 3)), *(u16 *)((u8 *)data_020fd942 + (*(u8 *)data_021202c8 << 3)));
}

#pragma thumb reset
