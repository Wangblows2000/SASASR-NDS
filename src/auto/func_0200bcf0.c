/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064ac0();

void func_0200bcf0(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        func_02064ac0(data_02118c0c, 0xc60fe87a, 0x76dbcf18, 0x396e38cc, 0, 1);
        return;
    }
    func_02064ac0(data_02118c0c, 0xc60fe87a, 0xfd68adda, 0x8e03d68e, 0, 1);
}

#pragma thumb reset
