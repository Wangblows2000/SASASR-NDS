/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121b7c[];
s32 func_020d8054();
void func_020b56dc();
s32 func_020d7fc0();
s32 func_020d8410();

void func_020b5690(void) {
    s32 t0 = func_020d83fc();
    func_020d8054((*(u32 *)((u8 *)data_02121b7c + 0x4) + 0x1294));
    s32 t1 = *(u32 *)((u8 *)data_02121b7c + 0x4);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)data_02121b7c + 0x4) + 0x12de) == 9) {
        func_020d7fc0((t1 + 0x1294), 0x22f5341, 0, (u32)func_020b56dc, 0);
    }
    func_020d8410(t0);
}

#pragma thumb reset
