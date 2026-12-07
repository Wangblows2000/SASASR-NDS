#include <nitro/types.h>

#pragma thumb on

s32 func_02073b60(void);
void func_020d6ec8(u32 ms);
void func_02091088(void);
BOOL func_02044088(u8 *o);
void func_02044104(u8 *o);

BOOL func_02044214(u8 *o, s32 flag)
{
    s32 s = func_02073b60();
    while (s == 1) {
        func_020d6ec8(16);
        if (flag == 1) {
            func_02091088();
        }
        if (func_02044088(o)) {
            func_02044104(o);
            return FALSE;
        }
        if (o[0x31b6] != 0) {
            return FALSE;
        }
        s = func_02073b60();
    }
    switch (s) {
    case 0:
    default:
        return TRUE;
    case 3:
        if (func_02044088(o)) {
            func_02044104(o);
        }
        return FALSE;
    case 2:
        return TRUE;
    }
}

#pragma thumb reset
