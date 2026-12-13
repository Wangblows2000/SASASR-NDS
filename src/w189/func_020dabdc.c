#include <nitro/types.h>

extern s32 data_02113d0c;
void func_020d8478(u32 t);
s32 func_020daa74(void);
s32 func_020da584(s32 a, s32 b);
s32 func_020daa50(s32 a);

#pragma thumb on
void func_020dabdc(void)
{
    s32 saved;
    func_020d8478(0x360000);
    saved = data_02113d0c;
    data_02113d0c = 0xe;
    if (func_020daa74() != 1) {
        while (func_020da584(2, 0) != 0) {
            func_020d8478(0x51d23);
        }
        while (func_020daa50(1) == 0) {
            func_020d8478(5);
        }
    }
    data_02113d0c = saved;
}
#pragma thumb reset
