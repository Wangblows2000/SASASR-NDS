/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0212947c[];
extern u8 data_02129484[];
s32 func_020cb064();
s32 func_020cb0d4();
s32 func_020d8410();

s32 func_020cc614(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_0212947c;
    s32 t2 = func_020cb064(data_02129484);
    *(u32 *)data_0212947c = p0;
    if (t2 != 0) {
        func_020cb0d4(data_02129484);
    }
    func_020d8410(t0);
    return t1;
}

#pragma thumb reset
