/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212513c[];
extern u8 data_021252dc[];
extern u8 data_02113a38[];
extern u8 data_021252e0[];
extern u8 data_02113a40[];
extern u8 data_021252cc[];

void func_020c22d4(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212513c + 0x8) + 0x74);
    s32 t1 = *(u32 *)((u8 *)data_0212513c + 0x8);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212513c + 0x8) + 0x74) + 0x44) != 0) {
        s32 v2 = *(u32 *)((u8 *)data_0212513c + 0x4);
        if (*(u32 *)((u8 *)data_0212513c + 0x4) != 0) {
            s32 t3 = (*(u32 *)((u8 *)data_0212513c + 0xc) * 0x18);
            *(u32 *)((u8 *)data_02113a38 + 0x18) = *(u32 *)((u8 *)data_021252dc + (*(u32 *)((u8 *)data_0212513c + 0xc) * 0x18));
            *(u32 *)((u8 *)data_02113a38 + 0x1c) = *(u32 *)((u8 *)data_021252e0 + t3);
            v2 = (s32)data_02113a40;
        } else {
            v2 = ((s32)data_021252cc + (*(u32 *)((u8 *)data_0212513c + 0xc) * 0x18));
        }
        ((s32 (*)())*(u32 *)((u8 *)t0 + 0x44))(t1, t0, p1, p2, v2);
    }
}

#pragma thumb reset
